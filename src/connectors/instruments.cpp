#include <nan.h>
#include <iostream>
#include <node.h>


#include "../include/headers.h"

// #include "../lib/calibrate/calibrate.h"
// #include "../lib/close/close.h"
#include "../lib/connect/connect.h"
#include "../lib/info/info.h"
// #include "../lib/measure/measure.h"
// #include "../lib/waitTrigger/waitTrigger.h"

using namespace v8;
using namespace Nan;

void Init(Local<Object> exports) {
  // NODE_SET_METHOD(exports, "calibrate", Calibrate);
  // NODE_SET_METHOD(exports, "close", Close);
  NODE_SET_METHOD(exports, "connect", Connect);
  NODE_SET_METHOD(exports, "info", InstrumentInfo);
  // NODE_SET_METHOD(exports, "measure", Measure);
  // NODE_SET_METHOD(exports, "waitTrigger", WaitTrigger);
}

NAN_MODULE_WORKER_ENABLED(crseries, Init)
