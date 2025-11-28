#include <nan.h>
#include <iostream>
#include <node.h>

#ifdef _WIN32
# include <io.h>
#endif

extern "C" {
  #include "./TSApi.h"
}

// External error callback
Nan::Callback* onProgressCallback;
Nan::Callback* onErrorCallback;

//-------------------------------------------------------------------------------
// This is a single threaded application which uses one global GetOption-string-buffer.
// Define it here once for simplification. Multithreaded apps should use individual buffers.
// Sometimes the debug versions of GetOption is used for simplification. Do not use the debug versions in multithreaded apps.
// 256 bytes should be enough.
static char sBuffer[256] = {};
static I1_UInteger sBufferLength = 256;

#include "./resource.h"
#include "./utils.h"
#include "./callbacks.h"
