/* eslint-disable no-unused-vars, global-require, prettier/prettier */

/** Connectors to implement Color Management Module
 * Those methods will be called by Coraye main program
 */
module.exports = config => {
  return {
    /** ***** Calibration apply module ****** */

    // applyCalibrationInterface: applyCalibration.interface,
    // applyCalibration: applyCalibration.method,

    /** ***** Calibration calculation module ****** */

    // calculCalibrationInterface: calculCalibration.interface,
    // calculCalibration: calculCalibration.method,

    /** ***** Calcul profile module ****** */

    // calculProfileInterface: calculProfile.interface,
    // calculProfile: calculProfile.method,

    // /** ***** Convert color from profile module ****** */
    //
    // colorConvertInterface: colorConverter.interface,
    // colorConvert: colorConverter.method,

    /** ***** Chart generation module ****** */

    // createChartInterface: createChart.interface,
    // createChart: createChart.method,

    /** ***** Create Gamut module ****** */

    // createGamutInterface: createGamut.interface,
    // createGamut: createGamut.method
  };
};
