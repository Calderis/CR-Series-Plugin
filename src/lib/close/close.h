#include <nan.h>
#include <iostream>
#include <node.h>

#ifndef _WIN32
# include <unistd.h>
#endif

using namespace v8;
using namespace std;
using namespace Nan;

void Close(const v8::FunctionCallbackInfo<Value>& args) {
  // Local<Object> options = To<Object>(args[0]).ToLocalChecked();
  // Callback* onProgressCallback = new Callback(args[1].As<Function>());
  Callback* onSuccessCallback = new Callback(args[2].As<Function>());
  Callback* onErrorCallback = new Callback(args[3].As<Function>());

  try {
    // We are done, let's close the device
    if (dev != NULL) {
      cEC = I1_CloseDevice(dev);
      dev = NULL;
    } else {
      printf("No device to close.\n");
    }

    // Close the library (mandatory on Windows). This also closes all open devices and releases internal objects.
    cEC = I1_SetGlobalOption(I1_RESET, I1_ALL);

    onSuccess(onSuccessCallback);
  } catch (const std::exception &e) {
    std::cout << e.what() << std::endl;
    onError(onErrorCallback, e.what());
  } catch (...) {
    std::cout << "\nunknown EXCEPTION" << std::endl;
    onError(onErrorCallback, (char *)"unknown EXCEPTION");
  }
}
