#include <nan.h>
#include <iostream>
#include <node.h>
#include <sstream>

#ifndef _WIN32
# include <unistd.h>
#endif

using namespace v8;
using namespace std;
using namespace Nan;

class DetectWorker : public Nan::AsyncWorker {
 public:
  DetectWorker(Nan::Callback *callback)
    : Nan::AsyncWorker(callback) {}
  ~DetectWorker() {}

  // Executed inside the worker-thread.
  void Execute () {
    WaitForButton(dev);
  }

  // Executed when the async work is complete
  void HandleOKCallback () {
    Nan::HandleScope scope;
    onSuccess(callback);
  }
};


void WaitTrigger(const v8::FunctionCallbackInfo<Value>& args) {
  // Local<Object> options = To<Object>(args[0]).ToLocalChecked();
  Callback* onProgressCallback = new Callback(args[1].As<Function>());
  Callback* onSuccessCallback = new Callback(args[2].As<Function>());
  Callback* onErrorCallback = new Callback(args[3].As<Function>());

  if (dev != NULL) {
    onProgress(onProgressCallback, 15, (char *)"Press button to continue");

    DetectWorker* worker = new DetectWorker(onSuccessCallback);
    Nan::AsyncQueueWorker(worker);
  } else {
    onError(onErrorCallback, (char *)"Require instrument to be connected and opened");
  }
}
