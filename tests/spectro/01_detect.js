const Plugin = require("../../index");
const common = require("../common");

const { expect } = common;

/* global it */
/* eslint-disable prefer-arrow-callback, func-names, prefer-destructuring */

it("Detect", function(done) {
  Plugin.detect()
    .then(deviceList => {
      expect(deviceList).to.be.an("array");

      if (deviceList.length) {
        deviceList.forEach(device => {
          expect(device).to.include.all.keys(
            "name",
            "shortname",
            "identifier",
            "manufacturer",
            "type",
            "sdk", // { name, version, copyright }
            "filters", // [{ name, description , value }]
            "config", // { usbPort }
            "capabilities", // { emissive, reflective, transmissive, spectral, density, patchUnit, patchRow }
            "images" // [{ name, path, type, info }]
          );
        });
      }

      done();
    })
    .catch(done);
});
