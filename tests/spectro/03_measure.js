const Plugin = require("../../index");
const common = require("../common");

const { expect } = common;

/* global it */
/* eslint-disable prefer-arrow-callback, func-names, prefer-destructuring */

it("Calibrate", function(done) {
  const usbPort = 1;

  Plugin.connect(usbPort)
    .then(device => {
      Plugin.calibrate(device)
        .then(() => {
          done();
        })
        .catch(done);
    })
    .catch(done);
});

it("Spot color", function(done) {
  const usbPort = 1;

  Plugin.connect(usbPort)
    .then(device => {
      Plugin.spotColor(device)
        .then(measure => {
          expect(measure).to.have.property("colors");
          measure.colors.forEach(color => {
            expect(color).to.include.all.keys("Lab", "Lch", "XYZ", "spectrum");
          });
          done();
        })
        .catch(done);
    })
    .catch(done);
});
