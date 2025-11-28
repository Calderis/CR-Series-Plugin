/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** Connect instrument encapsuler
 * @param Object, options
 * @param Function, onProgress (progress, message)
 * @param Function, onSuccess ()
 * @param Function, onError (error)
 * @return Promise
 */
module.exports = (config, options = {}, onProgress, onSuccess, onError) => {
  try {
    console.log("Spectro - Connect", config, options);
    instruments.close(options, onProgress || silence, () => {
      instruments.connect(options, onProgress || silence, onSuccess || silence, onError || silence);
    }, onError || silence);
  } catch (err) {
    onError(err);
  }
}
