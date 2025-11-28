const calibrate = require("./calibrate/calibrate");
const close = require("./close/close");
const connect = require("./connect/connect");
const info = require("./info/info");
const measure = require("./measure/measure");
const waitTrigger = require("./waitTrigger/waitTrigger");

/** ***** Index lib ****** */

/* Parameters abreviations description
 * p => params
 * oP => onProgress
 * oS => onSuccess
 * oE => onError
 */
module.exports = config => ({
  calibrate: (p, oP, oS, oE) => calibrate(config, p, oP, oS, oE),
  close: (p, oP, oS, oE) => close(config, p, oP, oS, oE),
  connect: (p, oP, oS, oE) => connect(config, p, oP, oS, oE),
  info: (options) => info(config, options),
  measure: (p, oP, oS, oE) => measure(config, p, oP, oS, oE),
  waitTrigger: (p, oP, oS, oE) => waitTrigger(config, p, oP, oS, oE)
});
