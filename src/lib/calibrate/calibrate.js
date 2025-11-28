/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** Calibrate instrument encapsuler
 * @param Object, options
 * @param Function, onProgress (progress, message)
 * @param Function, onSuccess ()
 * @param Function, onError (error)
 * @return Promise
 */
module.exports = (config, options = {}, onProgress, onSuccess, onError) => {
  console.log("Spectro - Calibrate", config, options);
  try {
    const calibrate = () => {
      instruments.calibrate(
        options,
        onProgress || silence,
        onSuccess || silence,
        (message, code) => {
          if (code) {
            onProgress(14, message, {
              code: config.errors[code],
              retry: true
            });
          } else onError(message);
        }
      );
    }

    calibrate();

  } catch (err) {
    // Already managed
  }
}
