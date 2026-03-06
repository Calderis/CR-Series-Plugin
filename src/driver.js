const { SerialPort } = require('serialport');
const EventEmitter = require('events');

// Protocol Constants
const START_FLAG = Buffer.from([0x55, 0xAA]);
const CMD_INFO = 0xA1;
const CMD_MEASURE = 0xA6;
const CMD_CALIBRATE = 0xA5;

class CRDriver extends EventEmitter {
    constructor() {
        super();
        this.port = null;
        this.buffer = Buffer.alloc(0);
        this.queue = [];
        this.isBusy = false;
    }

    async connect(path = null) {
        if (this.port && this.port.isOpen) return;

        if (!path) {
            // Auto-detect
            const ports = await SerialPort.list();
            // Filter for likely candidates (CH340, CP210x, FTDI often used)
            // For now, just pick the first USB serial device if not specified
            const device = ports.find(p => p.path.includes('usb') || p.path.includes('USB'));
            console.log("device", device);
            if (device) path = device.path;
            else throw new Error("No instrument detected");
        }

        return new Promise((resolve, reject) => {
            this.port = new SerialPort({
                path,
                baudRate: 115200, // Assumed
                autoOpen: false
            });

            this.port.open(err => {
                if (err) return reject(err);

                this.port.on('data', data => this._onData(data));
                this.port.on('error', err => this.emit('error', err));
                this.port.on('close', () => this.emit('disconnect'));

                resolve();
            });
        });
    }

    close() {
        if (this.port && this.port.isOpen) {
            this.port.close();
        }
    }

    async getInfo() {
        return this._send(CMD_INFO);
    }

    async calibrate(type = 'white') {
        // 0x00: Zero (Black), 0x01: White
        const data = Buffer.from([type === 'black' ? 0x00 : 0x01]);
        return this._send(CMD_CALIBRATE, data);
    }

    async measure(mode = 0) { // 0: SCI, 1: SCE, 2: SCI+SCE
        // Data: Measurement method (UINT8)
        // Bit 0-1: 0:SCI, 1:SCE, 2:SCI&SCE
        // Bit 2-3: 0:No UV, 1:UV
        console.log("measure mode", mode);
        const data = Buffer.from([mode]);
        return this._send(CMD_MEASURE, data);
    }

    _send(cmdType, data = Buffer.alloc(0)) {
        console.log("send cmdType", cmdType);
        console.log("send data", `${data}`);
        return new Promise((resolve, reject) => {
            const len = data.length + 2; // Data + Checksum (2 bytes)

            // Packet: Start(2) + Cmd(1) + Len(4) + Data(N) + Checksum(2)
            const packet = Buffer.alloc(2 + 1 + 4 + data.length + 2);
            let offset = 0;

            START_FLAG.copy(packet, offset); offset += 2;
            packet.writeUInt8(cmdType, offset); offset += 1;
            packet.writeUInt32BE(len, offset); offset += 4; // Protocol says UINT32
            if (data.length > 0) {
                data.copy(packet, offset); offset += data.length;
            }

            // Checksum: Sum of Len bytes + Data bytes
            let checksum = 0;
            // Sum bytes of Len (4 bytes)
            checksum += (len >> 24) & 0xFF;
            checksum += (len >> 16) & 0xFF;
            checksum += (len >> 8) & 0xFF;
            checksum += len & 0xFF;

            // Sum bytes of Data
            for (const byte of data) {
                checksum += byte;
            }

            packet.writeUInt16BE(checksum & 0xFFFF, offset);

            this.queue.push({ cmdType, resolve, reject });
            this.port.write(packet);
        });
    }

    _onData(chunk) {
        this.buffer = Buffer.concat([this.buffer, chunk]);
        console.log("_onData", `${this.buffer}`);

        while (this.buffer.length >= 9) { // Min header size: Start(2)+Cmd(1)+Ack(1)+Len(4)
            // Check Start Flag
            if (this.buffer[0] !== 0x55 || this.buffer[1] !== 0xAA) {
                // Shift buffer until we find start flag
                const idx = this.buffer.indexOf(START_FLAG, 1);
                if (idx === -1) {
                    this.buffer = Buffer.alloc(0); // Discard all if no start flag found
                    return;
                }
                this.buffer = this.buffer.slice(idx);
                continue;
            }

            // const cmdType = this.buffer[2];
            const ack = this.buffer[3];
            const len = this.buffer.readUInt32BE(4);

            const totalPacketSize = 2 + 1 + 1 + 4 + len; // Start+Cmd+Ack+Len + (Data+Checksum)

            if (this.buffer.length < totalPacketSize) break; // Wait for more data

            // Extract Packet
            const packet = this.buffer.slice(0, totalPacketSize);
            this.buffer = this.buffer.slice(totalPacketSize);

            // Verify Checksum
            const dataLen = len - 2;
            const receivedChecksum = packet.readUInt16BE(packet.length - 2);

            // Calculate expected checksum
            let calcChecksum = 0;
            // Sum Len bytes
            calcChecksum += (len >> 24) & 0xFF;
            calcChecksum += (len >> 16) & 0xFF;
            calcChecksum += (len >> 8) & 0xFF;
            calcChecksum += len & 0xFF;
            // Sum Data bytes
            for (let i = 0; i < dataLen; i++) {
                calcChecksum += packet[8 + i];
            }

            if ((calcChecksum & 0xFFFF) !== receivedChecksum) {
                console.error("Checksum mismatch", calcChecksum, receivedChecksum);
                // Handle error?
            }

            // Handle Response
            const currentReq = this.queue.shift();
            if (currentReq) {
                if (ack === 0) {
                    const data = packet.slice(8, 8 + dataLen);
                    currentReq.resolve(this._parseResponse(currentReq.cmdType, data));
                } else {
                    currentReq.reject(new Error(`Device returned error ACK: ${ack}`));
                }
            }
        }
    }

    _parseResponse(cmd, data) {
        if (cmd === CMD_INFO) {
            // Parse Info string
            // Format: Model(STR) Opt(STR) HW(STR) SW(STR) ...
            // Since it's variable length strings, we might need to split by null or length?
            // Protocol says "STR type", usually length-prefixed or null-terminated?
            // Protocol says: "Len(UINT8) Content" for STR.
            return this._parseStrings(data);
        }
        if (cmd === CMD_MEASURE) {
            // Parse Measurement Data
            // Protocol says: 
            // Uint16 flags
            // Float SCI_reflectance[]
            // Float SCE_reflectance[]
            // ...
            return this._parseMeasurement(data);
        }
        return data;
    }

    _parseStrings(buffer) {
        const result = [];
        let offset = 0;
        while (offset < buffer.length) {
            const len = buffer[offset];
            offset++;
            if (offset + len > buffer.length) break;
            result.push(buffer.slice(offset, offset + len).toString('ascii'));
            offset += len;
        }
        return result;
    }

    _parseMeasurement(buffer) {
        // This is complex and depends on the struct alignment.
        // For now, return raw buffer or implement partial parsing.
        // Struct Standard Sample {
        // Uint16_t flags;
        // Float SCI_reflectance [];
        // Float SCE_reflectance [];
        // }

        let offset = 0;
        const flags = buffer.readUInt16BE(offset); offset += 2;
        // Protocol says "Big-endian in transmission". So use BE.

        // Actually, let's re-read protocol. "The big-endian in transmission".
        // So use BE for everything.

        // Flags (2 bytes)
        // Reflectance? "Float reflectance []". Size?
        // "if only 400-700nm is considered, the size can be set as 31"
        // Let's assume 31 floats (4 bytes each) = 124 bytes.

        const spectrum = [];
        for (let i = 0; i < 31; i++) {
            spectrum.push(buffer.readFloatBE(offset));
            offset += 4;
        }

        return { flags, spectrum };
    }
}

module.exports = new CRDriver();
