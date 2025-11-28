/* eslint-disable no-unused-vars, global-require, prettier/prettier */

/** Connectors to implement Spectrophotometer instruments
 * Those methods will be called by Coraye main program
 */
module.exports = config => {
  const spectrophotometers = require("../src/instruments/spectrophotometers")(config);
  const detect = require("../src/instruments/detect")(config);
  const measureColor = require("../src/instruments/measureColor")(config);
  // const measureColorRow = require("../src/instruments/measureColorRow")(config);
  // const measureIlluminant = require("../src/instruments/measureIlluminant")(config);

  return {
    /** ***** Get instruments list module ****** */

    list: spectrophotometers,

    /** ***** Detect Spectrophotometer ****** */

    detectInterface: detect.interface,
    detect: detect.method,

    /** ***** Measure color module ****** */

    measureColorInterface: measureColor.interface,
    measureColor: measureColor.method

    /** ***** Measure color row module ****** */

    // measureColorRowInterface: measureColorRow.interface,
    // measureColorRow: measureColorRow.method,

    /** ***** Measure illuminant module ****** */

    // measureIlluminantInterface: measureIlluminant.interface,
    // measureIlluminant: measureIlluminant.method
  };
};
