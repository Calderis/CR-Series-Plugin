/* eslint-disable no-unused-vars */

const bindings = require("bindings");
const instruments = bindings("instruments");
const silence = () => {};

/** ***** Measure color module ****** */

module.exports = config => {
  const lib = require("../lib")(config);

  return {
    /** Measure color interface
     * @param Object, options : options that could be passed
     * @return Object : Information about the measureColor method
     */
     interface: (options = {}) => {
       console.log("Measure color interface");
       let illuminationChoices = [{ text: "M0", value: "M0" }];

       lib.connect(options);
       const info = lib.info(options);
       lib.close(options);

       if (info) {
         illuminationChoices = info.illuminants.map(ill => ({ text: ill, value: ill }));

         let canSpot = false;

         info.measureModes.forEach(mode => {
           if (mode === "ReflectanceSpot") canSpot = true;
         });

         if (!canSpot) return null;
       }

       const interface = {
         parameters: {
           // illuminant: {
           //   type: "select",
           //   label: "label.illuminant",
           //   default: "D50",
           //   choices: [
           //     { text: "A", value: "A" },
           //     { text: "B", value: "B" },
           //     { text: "C", value: "C" },
           //     { text: "D50", value: "D50" },
           //     { text: "D55", value: "D55" },
           //     { text: "D65", value: "D65" },
           //     { text: "D75", value: "D75" },
           //     { text: "F2", value: "F2" },
           //     { text: "F7", value: "F7" },
           //     { text: "F11", value: "F11" },
           //   ]
           // },
           // observer: {
           //   type: "select",
           //   label: "label.observer",
           //   default: "TwoDegree",
           //   choices: [
           //     { text: "2°", value: "TwoDegree" },
           //     { text: "10°", value: "TenDegree" }
           //   ]
           // },
           illumination: {
             type: "select",
             label: "label.illumination",
             default: "M0",
             choices: illuminationChoices,
             require: {
               mode: "!emissive",
             }
           },
           calibrationMode: {
             type: "boolean",
             label: "label.calibration_precision",
             default: false
           }
         }
       };

       if (info) {
         interface.parameters.mode = {
           type: "select",
           label: "label.read_mode",
           default: "reflective",
           choices: [
             { text: "label.reading_mode.reflective", value: "reflective" },
             { text: "label.reading_mode.emissive", value: "emissive" }
           ]
         };
       }

       return [interface]
     },

    /** Measure color method
     * @param Object, options
     * @param Function, onProgress (progress, message)
     * @param Function, onSuccess ({ colors })
     * @param Function, onError (error)
     * @return Promise
     */
    method: (options = {}, onProgress, onSuccess, onError) => {
      let isClosed = false;
      let opt = {
        useButton: true,
        ...options,
        type: "DualReflectanceSpot" // ReflectanceSpot
      };

      const close = (closeOptions = {}) => {
        isClosed = true;
        return new Promise((res, rej) => lib.close(closeOptions, onProgress, res, rej));
      }

      const calibrate = () => {
        onProgress(10, "Ready to calibrate", {
          code: config.actions.CALIBRATION_REQUIRED,
          close,
          confirm: (newOpts = {}) => {
            // Do not trigger measure only if "close" has not been called
            if (!isClosed) {
              opt = {
                ...opt,
                ...newOpts
              };

              if (opt.mode === "emissive") {
                opt.type = "EmissionSpot";
              } else if (opt.illumination === "M1" || opt.illumination === "M2") {
                opt.type = "DualReflectanceSpot";
              } else opt.type = "ReflectanceSpot"

              lib.calibrate(opt, (p, m, d) => {
                onProgress(p, m, d);
                setTimeout(calibrate, 1000);
              }, measure, onError);
            }
          }
        });
      }

      const start = () => {
        // Do not trigger measure only if "close" has not been called
        if (!isClosed) {
          lib.measure(opt, (percent, message, details) => {
            if (details.retry) measure();
            if (details.code && details.code === config.errors.UNKNOW) {
              close(opt)
                .then(() => onError(message))
                .catch(err => {
                  console.error(err);
                  onError(message);
                });
            } else {
              onProgress(percent, message, details);
            }
          }, colors => {
            onProgress(100, "Color captured", { object: colors[0], close });

            // Chain process to measure multiple time in a row
            measure();
          }, err => {
            // Check instrument is connected
            const info = lib.info();
            if (info !== null && info.serialNumber !== null) measure();
            else lib.connect(opt, onProgress, calibrate, onError);
          });
        }
      }

      const measure = () => {
        if (opt.useButton) {
          lib.waitTrigger({}, () => {
            onProgress(15, "Ready to read spot", { code: config.actions.READY_TO_READ_SPOT, close })
          }, start, onError);
        } else start();
      }

      // Check instrument is connected
      const info = lib.info();
      if (info !== null && info.serialNumber !== null) calibrate();
      else lib.connect(opt, onProgress, calibrate, onError);
    }
  }
};
