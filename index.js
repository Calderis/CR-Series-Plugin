const driver = require("./src/driver");

const config = {
  actions: {
    CALIBRATION_REQUIRED: 101,
    SET_CALIBRATION_POSITION: 102,
    READY_TO_READ_SPOT: 103,
    READY_TO_READ_ILLUMINANT: 104,
    READY_TO_READ_STRIP: 105,
    READY_TO_READ_PATCH: 106,
    READY_TO_READ_WHITE_SOURCE: 107
  },
  errors: {
    UNKNOW: 501,
    BAD_SENSOR_POSITION: 502,
    NO_INSTRUMENT_CONNECTED: 503,
    FAIL_INSTRUMENT_CONNECTION: 504,
    READING_FAILED: 505,
    CALIBRATION_FAILED: 506,
    BATTERY_LOW: 507
  }
};

const instruments = {
  connect: (options, onProgress, onSuccess, onError) => {
    driver.connect()
      .then(() => onSuccess())
      .catch(err => onError(err.message));
  },
  detect: (options, onProgress, onSuccess, onError) => {
    console.log("detect");
    driver.connect()
      .then(() => driver.getInfo())
      .then(info => {
        console.log("info", info);
        const details = {
          model: info[0],
          serialNumber: info[4],
          firmware: info[3],
          hardware: info[2],
          close: () => driver.close()
        };
        onSuccess(details);
      })
      .catch(onError);
  },
  measureColor: (options, onProgress, onSuccess, onError) => {
    // options.calibrationMode (bool)
    // options.mode (string)

    if (options.calibrationMode) {
      // Calibrate
      const type = options.type || 'white';
      driver.calibrate(type)
        .then(() => onSuccess({}))
        .catch(err => onError(err.message));
    } else {
      // Measure
      driver.measure(0)
        .then(data => {
          // Convert driver data to plugin format
          const result = {
            spectrum: data.spectrum.join(','),
            lab: { l: 0, a: 0, b: 0 },
            xyz: { x: 0, y: 0, z: 0 }
          };

          const response = { 0: result };
          onSuccess(response);
        })
        .catch(err => onError(err.message));
    }
  },
  info: (options, onProgress, onSuccess, onError) => {
    driver.getInfo()
      .then(info => {
        const details = {
          model: info[0],
          serialNumber: info[4],
          firmware: info[3],
          hardware: info[2]
        };
        onSuccess(details);
      })
      .catch(err => onError(err.message));
  }
};

/** ————— EXAMPLE ————— */
instruments.detect({
  calibrationMode: true,
  useButton: true,
  illumination: "M0",
  observer: "TenDegree"
  // illuminant: "D50"
}, (progress, message, details) => {
  console.log("Index onProgress", progress, message, details);
  if (details.close) closeMethod = details.close;
}, data => {
  if (data.close) closeMethod = data.close;
  console.log("Index onSuccess", data);
}, (error, code) => {
  console.log("Index onError", error);
  console.log("Index onError Code", code);
});
// instruments.measureColor({
//   calibrationMode: true,
//   useButton: true,
//   patchCount: 24,
//   illumination: "M0",
//   observer: "TenDegree"
//   // illuminant: "D50"
// }, (progress, message, details) => {
//   console.log("Index onProgress", progress, message, details);
//
//   if (details.code === 101) details.confirm();
//   if (details.close) closeMethod = details.close;
// }, data => {
//   if (data.close) closeMethod = data.close;
//   console.log("Index onSuccess", data);
// }, (error, code) => {
//   console.log("Index onError", error);
//   console.log("Index onError Code", code);
// });
/** ————— EXAMPLE ————— */

module.exports = config => ({
  instruments,
  close: () => driver.close()
});
