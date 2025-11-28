/* eslint-disable no-unused-vars, global-require */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** ***** Detect spectrophotometer ****** */

module.exports = config => {
  console.log("Detect");
  const lib = require("../lib")(config);

  return {
    /** Detect spectrophotometer interface
     * @param Object, options : options that could be passed
     * @return Object : Information about the createChart method
     */
    interface: (options = {}) => ({}),

    /** Detect spectrophotometer method
     * @param Object, options
     * @param Function, onProgress (progress, message)
     * @param Function, onSuccess ({ tifs, ti2 })
     * @param Function, onError (error)
     * @return Promise
     */
    method: (options = {}, onProgress, onSuccess, onError) => {
      console.log("Detect method");
      const spectrophotometers = require("./spectrophotometers")(config);

      instruments.connect({}, onProgress, () => {
        let info = lib.info(options);
        lib.close(options, onProgress, () => onSuccess(info), onError);
      }, onError);
    }
  }
};
