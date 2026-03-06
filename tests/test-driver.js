const driver = require('../src/driver');
const assert = require('assert');
const EventEmitter = require('events');

// Mock SerialPort
class MockPort extends EventEmitter {
    constructor(path, options) {
        super();
        this.path = path;
        this.isOpen = false;
    }
    open(cb) {
        this.isOpen = true;
        setTimeout(cb, 10);
    }
    write(data) {
        console.log('MockPort Write:', data.toString('hex'));
        // Simulate response based on command
        const cmd = data[2];
        if (cmd === 0xA1) { // Info
            // Response: 55 AA A1 00 [Len] [Data] [Checksum]
            // Data: "Test" -> Len(1) + Str(4) = 5 bytes: 04 54 65 73 74
            // Checksum: 2 bytes
            // Len Field = Data(5) + Checksum(2) = 7

            const len = 7;
            const response = Buffer.from([
                0x55, 0xAA, 0xA1, 0x00,
                0x00, 0x00, 0x00, 0x07, // Len = 7
                0x04, 0x54, 0x65, 0x73, 0x74, // Data
                0x00, 0x00 // Placeholder Checksum
            ]);

            // Calc Checksum
            let checksum = 0;
            checksum += 7; // Len (0+0+0+7)
            checksum += 0x04 + 0x54 + 0x65 + 0x73 + 0x74; // Data

            response.writeUInt16BE(checksum & 0xFFFF, response.length - 2);

            setTimeout(() => this.emit('data', response), 50);
        }
        else if (cmd === 0xA6) { // Measure
            // Response: 55 AA A6 00 [Len] [Data...] [Checksum]
            // Data: Flags(2) + 31 Floats (124) = 126 bytes
            // Checksum: 2 bytes
            // Len = 126 + 2 = 128
            const len = 128;
            const response = Buffer.alloc(8 + 126 + 2);
            let offset = 0;
            response.writeUInt16BE(0x55AA, offset); offset += 2;
            response.writeUInt8(0xA6, offset); offset += 1;
            response.writeUInt8(0x00, offset); offset += 1; // Ack
            response.writeUInt32BE(len, offset); offset += 4;

            // Data
            response.writeUInt16BE(0x1234, offset); offset += 2; // Flags
            for (let i = 0; i < 31; i++) {
                response.writeFloatBE(0.5, offset); offset += 4;
            }

            // Checksum
            let checksum = 0;
            checksum += (len >> 24) & 0xFF;
            checksum += (len >> 16) & 0xFF;
            checksum += (len >> 8) & 0xFF;
            checksum += len & 0xFF;

            // Data is from index 8 to end-2
            for (let i = 8; i < response.length - 2; i++) {
                checksum += response[i];
            }
            response.writeUInt16BE(checksum & 0xFFFF, response.length - 2);

            setTimeout(() => this.emit('data', response), 50);
        }
    }
    close() { }
}

// Mock SerialPort module
const SerialPort = {
    list: async () => [{ path: '/dev/tty.usbserial-123' }]
};
global.MockSerialPort = MockPort;

// Hijack require('serialport') - tricky in node, so we'll inject into driver if possible
// Or just modify driver to accept port class. 
// For this test, let's just modify the driver instance's port creation logic or mock require.
// Since we can't easily mock require without a library, let's assume the driver uses the global SerialPort if available or we monkeypatch.

// Monkeypatching driver.connect is easier
driver.connect = async function () {
    this.port = new MockPort('/dev/tty.mock');
    return new Promise(resolve => {
        this.port.open(() => {
            this.port.on('data', d => this._onData(d));
            resolve();
        });
    });
};

async function runTest() {
    console.log('Connecting...');
    await driver.connect();
    console.log('Connected.');

    console.log('Getting Info...');
    const info = await driver.getInfo();
    console.log('Info:', info);
    assert.deepStrictEqual(info, ['Test']);

    console.log('Measuring...');
    const measure = await driver.measure(0);
    console.log('Measure Flags:', measure.flags.toString(16));
    console.log('Spectrum Length:', measure.spectrum.length);
    assert.strictEqual(measure.flags, 0x1234);
    assert.strictEqual(measure.spectrum.length, 31);
    assert.strictEqual(measure.spectrum[0], 0.5);

    console.log('Tests Passed!');
}

runTest().catch(err => {
    console.error('Test Failed:', err);
    process.exit(1);
});
