/* eslint-disable no-unused-vars, prettier/prettier */

/** Events emitted by Coraye software
 * You can connect specific logic here
 */
module.exports = {
  /** Received when instrument is pluggued
   * @param Object, spectro object
   */
  // onConnectInstrument: spectro => {},

  /** Received when instrument is unpluggued
   * @param Object, spectro object
   */
  // onDisconnectInstrument: spectro => {},

  /** Received when file is imported
   * @param Object, color, table, illuminant, profile, image, control or lab object
   */
  // onImportFile: file => {},

  /** Received when color is captured
   * @param Object, color object
   */
  // onColorCapture: color => {},

  /** Received when illuminant is captured
   * @param Object, illuminant object
   */
  // onIlluminantCapture: illuminant => {},

  /** Received when profile is created
   * @param Object, profile object
   */
  // onCreateProfile: profile => {},

  /** Received when table is created
   * @param Object, table object
   */
  // onCreateTable: table => {},

  /** Received when calibration is created
   * @param Object, calibration object
   */
  // onCreateCalibration: calibration => {},

  /** Received when print control reference is generated
   * @param Object, control object
   */
  // onCreatePrintControlReference: control => {},

  /** Received when print control is generated
   * @param Object, control object
   */
  // onCreatePrintControl: control => {}
};
