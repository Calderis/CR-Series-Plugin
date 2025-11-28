#include <stdio.h>
#include <nan.h>

#ifdef _WIN32
# include <io.h>
#endif

using v8::Local;
using Nan::Callback;
using Nan::New;
using v8::String;

using namespace v8;
using namespace std;

void triggerCallback(Callback *callback, double argsNumber, Local<Value> *argv) {
  callback->Call(argsNumber, argv);
}

/** On progress function
 * @Param Callback, callback
 * @Param Double, percent: from 0 to 100
 * @Param String, str: Message to explain what's happening
 * Example: onProgress(onProgressCallback, 90, (char *)"Message");
 */
void onProgress (Callback *callback, double percent, char const *str, Local<Object> obj = New<Object>()) {
  Local<String> message = New<String>(str).ToLocalChecked();
  Local<Number> progress = New<Number>(percent);

  Local<Value> argv[] = { progress, message, obj };

  triggerCallback(callback, 3, argv);
}

/** Return error
 * @Param Callback, callback
 * @Param String, str: Message to explain what's happening
 */
void onError (Callback *callback, char const *str) {
  Local<String> error = New<String>(str).ToLocalChecked();

  Local<Value> argv[] = { error };

  triggerCallback(callback, 1, argv);
}

/** Return success
 * @Param Callback, callback
 * @Param Object, obj
 */
void onSuccess (Callback *callback, Local<Object> obj = New<Object>()) {
  Local<Value> argv[] = { obj };

  triggerCallback(callback, 1, argv);
}
