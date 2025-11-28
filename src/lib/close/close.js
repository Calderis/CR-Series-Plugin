/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** Close instrument encapsuler
 * @param Object, options
 * @param Function, onProgress (progress, message)
 * @param Function, onSuccess ()
 * @param Function, onError (error)
 * @return Promise
 */
module.exports = (config, options = {}, onProgress, onSuccess, onError) => {
  try {
    console.log("Spectro - Close", config, options);
    instruments.close(options, onProgress || silence, onSuccess || silence, onError || silence);
  } catch (err) {
    onError(err);
  }
}
