const Plugin = require("../../index");
const common = require("../common");

const { expect } = common;

/* global it */
/* eslint-disable prefer-arrow-callback, func-names, prefer-destructuring */

it("Open", function(done) {
  const usbPort = 1;

  Plugin.open(usbPort)
    .then(device => {
      expect(device).to.include.all.keys(
        "name",
        "shortname",
        "brand",
        "type",
        "filters",
        "config",
        "properties",
        "images"
      );
    })
    .catch(done);
});

it("Close", function(done) {
  const usbPort = 1;

  Plugin.close(usbPort)
    .then(device => {
      expect(device).to.include.all.keys(
        "name",
        "shortname",
        "brand",
        "type",
        "filters",
        "config",
        "properties",
        "images"
      );
    })
    .catch(done);
});
