### Types
String: `Local<String> myString = New<String>("foo").ToLocalChecked();`
Number: `Local<Number> percent = New<Number>(90);`

#### Valeur NULL
Null()

#### Callback
```
Nan::Callback* onProgressCallback = new Nan::Callback(info[1].As<Function>());
Nan::Callback* onSuccessCallback = new Nan::Callback(info[2].As<Function>());
Nan::Callback* onErrorCallback = new Nan::Callback(info[3].As<Function>());
```

Then call like

```
Local<String> result = New<String>("foo").ToLocalChecked();
Local<Number> percent = New<Number>(90);

Local<Value> argv[] = {
  percent,
  result
};

onProgressCallback->Call(2, argv);
```


#### Objects
JS
```
let obj = {
  foo: 'foo',
  bar: 'bar',
  baz: 'baz'
};
console.log(obj.foo);
console.log(obj.bar);
console.log(obj.baz);
```

C++
```
using Nan::New;
using std::cendl;
using std::cout;
using v8::Local;
using v8::Object;
using v8::String;
Local<Object> obj = New<Object>();
obj->Set(New<String>("foo").ToLocalChecked(), New<String>("foo").ToLocalChecked());
obj->Set(New<String>("bar").ToLocalChecked(), New<String>("bar").ToLocalChecked());
obj->Set(New<String>("baz").ToLocalChecked(), New<String>("baz").ToLocalChecked());
cout << obj->Get(New<String>("foo").ToLocalChecked()) << cendl;
cout << obj->Get(New<String>("bar").ToLocalChecked()) << cendl;
cout << obj->Get(New<String>("baz").ToLocalChecked()) << cendl;
```

#### Async code
**detect.h**
```
#include <stdio.h>

class DetectWorker : public Nan::AsyncWorker {
 public:
  DetectWorker(Nan::Callback *callback)
    : Nan::AsyncWorker(callback) {}
  ~DetectWorker() {}

  // Executed inside the worker-thread.
  void Execute () {
    //
  }

  // Executed when the async work is complete
  void HandleOKCallback () {
    Nan::HandleScope scope;

    callback->Call(
      0, // Number of arguments (0 if empty)
      NULL // Arguments (NULL if empty)
    );
  }
};
```

**Method**
```
#include "include/detect.h"

/* Detect
 * List all connected devices
 */
 NAN_METHOD(Detect) {
   v8::Local<Function> callback = info[0].As<Function>();

   Nan::Callback* nanCallback = new Nan::Callback(callback);
   DetectWorker* worker = new DetectWorker(nanCallback);
   Nan::AsyncQueueWorker(worker);
 }
```
