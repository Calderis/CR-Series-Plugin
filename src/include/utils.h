#include <stdio.h>
#include <nan.h>
#include <string>

#ifdef _WIN32
# include <io.h>
#endif

using namespace v8;
using namespace Nan;

/* toString
 * Convert param to string value
 * @param info, param to convert
 */
Local<String> toString (Local<Value> info) {
  Nan::MaybeLocal<String> maybeStr = Nan::To<String>(info);
  Local<String> str;
  if (maybeStr.ToLocal(&str) == false) {
    ThrowError("Error converting argument to string");
  } else if (maybeStr.IsEmpty() == true) {
    ThrowError("Missing first parameter");
  }

  return str;
}

/* toNumber
 * Convert param to number value
 * @param info, param to convert
 */
Local<Number> toNumber (Local<Value> info) {
  Nan::MaybeLocal<Number> maybeNum = Nan::To<Number>(info);
  Local<Number> num;
  if (maybeNum.ToLocal(&num) == false) {
    ThrowError("Error converting argument to number");
  } else if (maybeNum.IsEmpty() == true) {
    ThrowError("Missing first parameter");
  }

  return num;
}
