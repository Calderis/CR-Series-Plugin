# CR-Series-Plugin
Architecture of Coraye plugin.

The plugin should be written in `javascript` but `C` and `C++` are supported through bindings.

## Installation
#### Node version
Coraye software does use **Node.js** `v14.18.2`, so it might be better to have the same version of node as well to prevent compatibility problem.

#### Yarn version
Please install **Yarn** as well. We do run with `v1.16.0`.

### Additional configuration
In order to support  `C` and `C++`, we do use `node-gyp`, so refer to https://github.com/nodejs/node-gyp for additional configuration specifications.

#### Install packages
You will require to install some packages first by doing `yarn install` at the root of the folder.

## Starting Plugin development
#### 1) Define plugin information
- Replace plugin name in `package.json` (Valid name :  `My-Plugin`, Incorrect name : `My Plugin`)
- Replace plugin description in `package.json`
- Replace plugin version in `package.json`
- Replace plugin author in `package.json`
- Replace plugin repository in `package.json`

#### 2) Run the project
Start the project with `node index` or `node .` where  `index` or `.` means `index.js`. This will run the Node instruction inside the `index.js` file.

#### 3) Running tests
Before submitting your plugin, all tests should pass. You can run them through the `yarn run test`.

## Developing with `C` or `C++`
It's possible to develop through `C` or `C++` by using the binding system. Basically you can develop everything you want. If you do require more examples for the `binding.gyp` file and the `my_plugin.cc` syntax go to https://github.com/nodejs/node-gyp.

To test if your code will run effectively, run `yarn rebuild`, if it pass then your code is ready to be packed.

## Make production build
#### 1) Make dist
In order to test the plugin, you will be required to do one more compilation for compatibility:
- `yarn compile` for node environment (testing purpose)
- `yarn compile:mac` for mac version
- `yarn compile:win` for windows version

You should have your plugin inside a zip that will have the same name as your plugin.

Then go on the Coraye software and upload your plugin

#### 2) Additional folders
You can specify additional folders or files to add to distribution compilation by specifying them inside the `package.json` with the field `includes`. It's an array that accept relative path to the root of your plugin.

Example:
```
{
  ..., // root of the package.json file
  "includes": [
    "lib"
  ]
}
```
Will add the **lib** folder to the distribution.

#### 3) Install specific files
It's possible to install special config file into user system by filling the `customFiles` field into the `package.json`.

A config file require some specification to be installed on the user computer. Example:

```
{
  ..., // root of the package.json file
  "customFiles": [{
    "mac": {
      "from": "config/custom.dylib",
      "to": "/usr/local/lib/custom.dylib"
    },
    "windows": {
      "from": "config/custom.dll",
      "to": "C:\Windows\System32\lib\custom.dll"
    }
  }]
}
```

**mac.from** : Path of the mac config file (Relative to plugin folder).
**mac.to** : Path where to install the mac config file (Absolute path).
**windows.from** : Path of the windows config file (Relative to plugin folder).
**windows.to** : Path where to install the windows config file (Absolute path).

In our example, the `custom.dylib` file inside the `[PLUGIN PATH]/config` folder will be copied to `/usr/local/lib/custom.dylib` path.
Still in our example, the `custom.dll` file inside the `[PLUGIN PATH]/config` folder will be copied to `C:\Windows\System32\lib\custom.dll` path.

**Notice** : To uninstall plugin, the file specified in `mac.to` or `windows.to` will be deleted.

**Warning** : You may consider simple file name/folder path (using kebab case or underscore case) for your config file, it is very easy to have conflicts because of file name. You should remove complicated characters such as `/\:.` since `/\` are used to split folders and `.` are used for files extensions.
Example of case to prevent: `C:\Users\My.Folder\lib\custom.dll`.
