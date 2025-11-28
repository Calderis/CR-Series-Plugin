const { promisify } = require("./src/utils");

/* eslint-disable global-require */

const config = {
  actions: {
    CALIBRATION_REQUIRED: 101,
    SET_CALIBRATION_POSITION: 102,
    READY_TO_READ_SPOT: 103,
    READY_TO_READ_ILLUMINANT: 104,
    READY_TO_READ_STRIP: 105,
    READY_TO_READ_PATCH: 106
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
}

const instruments = require("./connectors/instruments")(config);
const lib = require("./src/lib")(config);
const silence = () => {};
let closeMethod = null;

const exit = () => {
  if (closeMethod && typeof closeMethod === "function") closeMethod();
  else lib.close();
}

process.on("SIGINT", exit);
process.on("SIGTERM", exit);

/** ————— EXAMPLE ————— */
instruments.detect({
  calibrationMode: true,
  useButton: true,
  illumination: "M0",
  observer: "TenDegree"
  // illuminant: "D50"
}, (progress, message, details) => {
  console.log("Index onProgress", progress, message, details);
  if (details.close) closeMethod = details.close;
}, data => {
  if (data.close) closeMethod = data.close;
  console.log("Index onSuccess", data);
}, (error, code) => {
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

// module.exports = config => ({
//   colorManagement: require("./connectors/color-management")(config),
//   instruments,
//   files: require("./connectors/files")(config),
//   close: lib.close
// });
