/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** Measure instrument encapsuler
 * @param Object, options
 * @param Function, onProgress (progress, message)
 * @param Function, onSuccess ({ lab, spectrum })
 * @param Function, onError (error)
 * @return Promise
 */
module.exports = (config, options = {}, onProgress, onSuccess, onError) => {
  console.log("Spectro - Measure", config, options);
  const measure = () => {
    try {
      // if (!options.observer) options.observer = "TwoDegree";
      if (!options.illumination) options.illumination = "M0";
      // if (!options.illuminant) options.illuminant = "D50";

      instruments.measure(options, onProgress || silence, data => {
        if (Object.keys(data).length) {
          const colors = Object.values(data).map(c => {
            let color = {
              lab: {
                l: c["lab.l"],
                a: c["lab.a"],
                b: c["lab.b"]
              },
              xyz: {
                x: c["xyz.x"],
                y: c["xyz.y"],
                z: c["xyz.z"]
              },
              lch: {
                l: c["lch.l"],
                c: c["lch.c"],
                h: c["lch.h"]
              },
              luv: {
                l: c["luv.l"],
                u: c["luv.u"],
                v: c["luv.v"]
              },
              rgb: {
                r: c["rgb.r"],
                g: c["rgb.g"],
                b: c["rgb.b"]
              },
              spectrum: {},
              config: {
                illumination: options.illumination
              }
            };

            c.spectrum.split(",").forEach((spectralValue, index) => {
              let wavelength = `${380 + index * 10}`; // in nm
              const result = {};

              // Indexing by wavelength
              color.spectrum[wavelength] = Number(spectralValue) * 100;
            });

            return color;
          });

          onSuccess(colors);
        }
      }, (message, code) => {
        if (code) {
          let configError = config.errors.UNKNOW;

          if (code === "12") { // Device not connected
            configError = config.errors.NO_INSTRUMENT_CONNECTED;
          } else if (code === "52") { // Device communication error
            configError = config.errors.FAIL_INSTRUMENT_CONNECTION;
          } else if (code === "54") { // Not on white tile
            configError = config.errors.CALIBRATION_FAILED;
          } else if (code === "60") { // Strip recognition failed
            configError = config.errors.READING_FAILED;
          } else if (code === "62") { // Insufficient movement
            configError = config.errors.READING_FAILED;
          } else if (code === "63") { // Excessive movement
            configError = config.errors.READING_FAILED;
          } else if (code === "64") { // Early Scan start
            configError = config.errors.READING_FAILED;
          } else if (code === "66") { // Incomplete Scan
            configError = config.errors.READING_FAILED;
          } else if (code === "67") { // Device not moved
            configError = config.errors.READING_FAILED;
          } else {
            configError = config.errors.UNKNOW;
          }

          onProgress(20, message, {
            code: configError,
            retry: true
          });
        } else onError(message);
      });
    } catch (err) {
      // Already managed
    }
  }

  measure();
}
