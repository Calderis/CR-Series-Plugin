#include <nan.h>
#include <iostream>
#include <node.h>
#include <devguid.h>
#include <regex>
#include <SetupAPI.h>

// #ifndef _WIN32
// # include <unistd.h>
// #endif

using namespace v8;
using namespace std;
using namespace Nan;

void Connect(const v8::FunctionCallbackInfo<Value>& args) {
  // Local<Object> options = To<Object>(args[0]).ToLocalChecked();
  // Callback* onProgressCallback = new Callback(args[1].As<Function>());
  Callback* onSuccessCallback = new Callback(args[2].As<Function>());
  Callback* onErrorCallback = new Callback(args[3].As<Function>());

  I1_DeviceHandle *devices = NULL;
  I1_UInteger count = 0;

  try {
    // Close the library (mandatory on Windows). This also closes all open devices and releases internal objects.
    cEC = I1_SetGlobalOption(I1_RESET, I1_ALL);

    // ————— Check device —————
    cEC = I1_GetDevices(&devices, &count);
    printf("%i devices detected.\n", count);
    if (count < 1) {
      onError(onErrorCallback, (char *)"No instrument detected");
      return;
    }

    dev = devices[0];         // we operate with the first device. Select another one if there are multiple devices connected.
    cEC = I1_OpenDevice(dev); // open the device

    onSuccess(onSuccessCallback);
  } catch (const std::exception &e) {
    std::cout << e.what() << std::endl;
    onError(onErrorCallback, e.what());
  } catch (...) {
    std::cout << "\nunknown EXCEPTION" << std::endl;
    onError(onErrorCallback, (char *)"unknown EXCEPTION");
  }
}
