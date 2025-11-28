function importTest(name, testPath) {
  describe(name, function() {
    require(testPath);
  });
}

const common = require("./common");

describe("Example group", function() {
  importTest("Empty", "./example/empty");
});

describe("Spectrophotometer", function() {
  // Load all tests
  importTest("Print", "./spectro/print");
});
