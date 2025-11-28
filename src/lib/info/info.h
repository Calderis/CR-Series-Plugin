#include <nan.h>
#include <iostream>
#include <node.h>

#ifndef _WIN32
# include <unistd.h>
#endif

using namespace v8;
using namespace std;
using namespace Nan;

void InstrumentInfo(const v8::FunctionCallbackInfo<Value>& args) {
  // ————— Device connected —————
  Local<Object> details = New<Object>();

  // if (dev != NULL) {
  //   I1_GetOption(dev, I1_SERIAL_NUMBER, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("serialNumber").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  //
  //   I1_GetOption(dev, I1_AVAILABLE_MEASUREMENT_MODES, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("measureModes").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  //
  //   I1_GetOption(dev, I1_AVAILABLE_ILLUMINATIONS_KEY, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("illuminants").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  //
  //   I1_GetOption(dev, I1_HAS_UV_LED_KEY, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("hasUV").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  //
  //   I1_GetOption(dev, I1_HAS_UVCUT_FILTER_KEY, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("hasUVCut").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  //
  //   I1_GetOption(dev, I1_HAS_INDICATOR_LED_KEY, sBuffer, &sBufferLength);
  //   Nan::Set(details, New("hasLed").ToLocalChecked(), New(sBuffer).ToLocalChecked());
  // }

  args.GetReturnValue().Set(details);
}
