const fs = require("fs");
const path = require("path");
const ncp = require("ncp");
const zipFolder = require("zip-folder");

const { deleteDirectory } = require("../src/utils");

/* eslint-disable global-require, import/no-dynamic-require */

/**
 * Copy folder or file in an async way
 * @param String source, origin path of the file/folder
 * @param String destination, destination path of the file/folder
 * @return Promise
 */
const copy = (source, destination, filter = null) =>
  new Promise((resolve, reject) => {
    const options = {};
    ncp.limit = 16;
    if (filter) {
      // options.filter = filePath => {
      //   let shouldReturn = false;
      //   if (filePath.match(filter)) shouldReturn = true;
      //   console.log("f", filePath, shouldReturn);
      //   return shouldReturn;
      // };
      const sort = f => {
        return !filter.test(f);
      };
      options.filter = sort;
      // ncp.filter = sort;
    }
    ncp(source, destination, options, err => {
      if (err) reject(err);
      else {
        let counter = 0;
        const checkExist = () => {
          counter += 1;
          if (counter > 1000) {
            reject(
              new Error(
                `Fail to copy file. 10 seconds after and ${destination} still doesn't exist`
              )
            );
          } else if (fs.existsSync(destination)) {
            resolve(fs.existsSync(destination));
          } else setTimeout(checkExist, 10);
        };

        checkExist();
      }
    });
  });

const main = () => {
  const srcFolder = path.join(__dirname, "..");
  const packageJson = require(path.join(srcFolder, "package.json"));
  const distFolder = path.join(srcFolder, "dist");
  const packageFolder = path.join(distFolder, packageJson.name);
  const prodModulesPath = path.join(srcFolder, "prod_modules");

  if (!fs.existsSync(distFolder)) {
    fs.mkdirSync(distFolder);
  }

  if (!fs.existsSync(packageFolder)) {
    fs.mkdirSync(packageFolder);
    fs.mkdirSync(path.join(packageFolder, "build"));
  }

  const copyPromises = [
    copy(
      path.join(srcFolder, "index.js"),
      path.join(packageFolder, "index.js")
    ),
    copy(path.join(srcFolder, "build"), path.join(packageFolder, "build")),
    copy(path.join(srcFolder, "Frameworks"), path.join(packageFolder, "build", "Frameworks")),
    copy(
      path.join(srcFolder, "src"),
      path.join(packageFolder, "src"),
      /\.(cpp|h|c)$/
    ),
    copy(
      path.join(srcFolder, "connectors"),
      path.join(packageFolder, "connectors")
    )
  ];

  // Copy prod modules
  if (fs.existsSync(path.join(srcFolder, "prod_modules"))) {
    copyPromises.push(
      copy(prodModulesPath, path.join(packageFolder, "node_modules"))
    );
  }

  if (packageJson.includes) {
    packageJson.includes.forEach(include => {
      copyPromises.push(
        copy(path.join(srcFolder, include), path.join(packageFolder, include))
      );
    });
  }

  Promise.all(copyPromises)
    .then(() => {
      const packageExport = {
        name: packageJson.name,
        version: packageJson.version,
        main: packageJson.main,
        description: packageJson.description,
        author: packageJson.author,
        image: packageJson.image,
        gypfile: true,
        customFiles: packageJson.customFiles,
        dependencies: packageJson.dependencies
      };

      fs.writeFile(
        path.join(packageFolder, "package.json"),
        JSON.stringify(packageExport),
        err => {
          if (err) throw err;
          zipFolder(packageFolder, `${packageFolder}-${process.platform === "darwin" ? "MAC" : "WIN"}-${packageJson.version}.zip`, errZip => {
            if (errZip) throw errZip;
            else if (fs.existsSync(prodModulesPath)) {
              deleteDirectory(prodModulesPath);
            }
          });
        }
      );
    })
    .catch(console.error);
};

main();
