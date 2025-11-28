const Plugin = require("../../index");
const common = require("../common");

const { assert } = common;

/* global it */
/* eslint-disable prefer-arrow-callback, func-names, prefer-destructuring */

it("Print", function() {
  const printedValue = Plugin.print("test");
  assert.equal(printedValue, "test");
});
