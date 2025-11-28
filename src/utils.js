const fs = require("fs");
const { exec } = require("child_process");

const promisify = method =>
  new Promise((resolve, reject) => {
    try {
      method(resolve);
    } catch (err) {
      reject(err);
    }
  });

exports.promisify = promisify;

/**
 * Delete file
 * @param String filePath, path of the file we want to delete
 * @return Promise
 */
const deleteFile = filePath =>
  new Promise((resolve, reject) => {
    const command = process.platform === "win32" ? "del /f" : "rm";
    if (!filePath) reject(Error("Missing file path to delete"));

    exec(`${command} "${filePath}"`, error => {
      if (error) reject(error);
      else resolve();
    });
  });
module.exports.deleteFile = deleteFile;

/**
 * Delete directory
 * @param String directoryPath, path of the directory we want to delete
 * @return Promise
 */
const deleteDirectory = directoryPath =>
  new Promise((resolve, reject) => {
    const command = process.platform === "win32" ? "RMDIR /Q/S" : "rm -rf";
    if (!directoryPath) reject(Error("Missing directory path to delete"));

    exec(`${command} "${directoryPath}"`, error => {
      if (error) reject(error);
      else resolve();
    });
  });
module.exports.deleteDirectory = deleteDirectory;

/**
 * Move file in an async way
 * @param String source, origin path of the file/folder
 * @param String destination, destination path of the file/folder
 * @return Promise
 */
const move = (source, destination) =>
  new Promise((resolve, reject) => {
    fs.rename(source, destination, err => {
      if (err) reject(err);
      resolve(destination);
    });
  });
module.exports.move = move;
