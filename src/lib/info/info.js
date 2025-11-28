/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");

/** Info instrument encapsuler
 * @param Object, options
 * @return Promise
 */
module.exports = (config, options = {}) => {
  console.log("Spectro - Info", config, options);
  const info =  instruments.info(options);

  if (!Object.keys(info).length) return null;

  return info;
}
