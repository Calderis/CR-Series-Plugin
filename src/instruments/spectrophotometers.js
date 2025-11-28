const path = require("path");

const getStoriesPic = name => `assets/stories/${name}`;

module.exports = () => [
  {
    name: "Trésor Chroma CR2",
    shortname: "CR2",
    manufacturer: "3nh",
    identifier: "cr2",
    type: "Spectrophotometer",
    filters: [],
    vendor: 1155,
    product: 22336,
    config: {},
    images: {
      calibration: getStoriesPic("i1-calibrate.jpg"),
      connect: getStoriesPic("i1-connect.jpg"),
      captureColor: getStoriesPic("i1-capture-color.jpg"),
      captureLight: getStoriesPic("i1-capture-light.jpg")
    }
  }
];
