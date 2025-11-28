const Plugin = require("../../index");
const common = require("../common");

const { assert } = common;

/* global it */
/* eslint-disable prefer-arrow-callback, func-names, prefer-destructuring */

it("Set illuminant", function(done) {
  const usbPort = 1;
  const illuminant = null;

  Plugin.connect(usbPort)
    .then(device => {
      Plugin.setIlluminant(device, illuminant)
        .then(() => {
          done();
        })
        .catch(done);
    })
    .catch(done);
});

it("Get illuminant", function(done) {
  const usbPort = 1;

  Plugin.connect(usbPort)
    .then(device => {
      Plugin.getIlluminant(device)
        .then(illuminant => {
          assert.isNotNull(illuminant);
          done();
        })
        .catch(done);
    })
    .catch(done);
});
