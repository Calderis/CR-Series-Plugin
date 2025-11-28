#include <nan.h>
#include <iostream>
#include <node.h>

#ifndef _WIN32
# include <unistd.h>
#endif

using namespace v8;
using namespace std;
using namespace Nan;

void Calibrate(const v8::FunctionCallbackInfo<Value>& args) {
  Local<Object> options = To<Object>(args[0]).ToLocalChecked();
  // Callback* onProgressCallback = new Callback(args[1].As<Function>());
  Callback* onSuccessCallback = new Callback(args[2].As<Function>());
  Callback* onErrorCallback = new Callback(args[3].As<Function>());

  try {
    if (dev != NULL) {
      Local<Value> type = Nan::Get(options, New("type").ToLocalChecked()).ToLocalChecked();
      Local<Value> calibrationMode = Nan::Get(options, New("calibrationMode").ToLocalChecked()).ToLocalChecked();
      Local<Boolean> highCalibrationMode = To<Boolean>(calibrationMode).ToLocalChecked();

      if (highCalibrationMode->Value()) {
        // activate precision calibration on the device. See PrecisionCalibrationDemo() how to handle it better
        sEC = I1_SetOption(dev, I1_PRECISION_CALIBRATION_KEY, I1_YES);
      } else {
        // activate precision calibration on the device. See PrecisionCalibrationDemo() how to handle it better
        sEC = I1_SetOption(dev, I1_PRECISION_CALIBRATION_KEY, I1_NO);
      }

      cEC = I1_SetOption(dev, I1_MEASUREMENT_MODE, *Nan::Utf8String(To<String>(type).ToLocalChecked()));
      cEC = I1_Calibrate(dev);

      onSuccess(onSuccessCallback);
    } else {
      onError(onErrorCallback, (char *)"Require instrument to be connected and opened");
    }
  } catch (const std::exception &e) {
    std::cout << e.what() << std::endl;
    onError(onErrorCallback, e.what());
  } catch (...) {
    std::cout << "\nunknown EXCEPTION" << std::endl;
    onError(onErrorCallback, (char *)"unknown EXCEPTION");
  }
}
