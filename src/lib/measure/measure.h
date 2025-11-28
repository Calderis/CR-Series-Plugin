#include <nan.h>
#include <iostream>
#include <node.h>
#include <sstream>
#include <regex>

#ifndef _WIN32
# include <unistd.h>
#endif

using namespace v8;
using namespace std;
using namespace Nan;

void Measure(const v8::FunctionCallbackInfo<Value>& args) {
  Local<Object> options = To<Object>(args[0]).ToLocalChecked();
  // Callback* onProgressCallback = new Callback(args[1].As<Function>());
  Callback* onSuccessCallback = new Callback(args[2].As<Function>());
  Callback* onErrorCallback = new Callback(args[3].As<Function>());

  int patchNumber = 1;

  try {
    if (dev != NULL) {
      Local<Object> colors = New<Object>();
      std::vector<float> spectrum(SPECTRUM_SIZE);
      float tristimulus[TRISTIMULUS_SIZE] = {};

      /** Measurement mode is set up in the calibration step
       * We get it there to check if we're reading a row (and set specfics options)
       */
      cEC = I1_GetOption(dev, I1_MEASUREMENT_MODE, sBuffer, &sBufferLength);
      std::string mode(sBuffer);

      // Not illuminant capture
      if (mode == I1_EMISSION_SPOT) {
        // Emissive mode does not require any filter nor illuminant mode
      } else if (mode != I1_AMBIENT_LIGHT_SPOT) {

        // // // Set Illuminant
        // Local<Value> illuminant = Nan::Get(options, New("illuminant").ToLocalChecked()).ToLocalChecked();
        // if (illuminant != Null()) {
        //   cEC = I1_SetOption(dev, ILLUMINATION_KEY, *Nan::Utf8String(illuminant->ToString()));
        // }
        //
        // // Set Observer
        // Local<Value> observer = Nan::Get(options, New("observer").ToLocalChecked()).ToLocalChecked();
        // if (observer != Null()) {
        //   cEC = I1_SetOption(dev, OBSERVER_KEY, *Nan::Utf8String(observer->ToString()));
        // }

        // Let's define patch count
        Local<Value> patchCount = Nan::Get(options, New("patchCount").ToLocalChecked()).ToLocalChecked();
        patchNumber = patchCount->Int32Value(GetCurrentContext()).ToChecked();

        // Is reading a row ?
        if (mode == I1_REFLECTANCE_SCAN || mode == I1_DUAL_REFLECTANCE_SCAN) {
          cEC = I1_GetOption(dev, I1_AVAILABLE_PATCH_RECOGNITIONS_KEY, sBuffer, &sBufferLength);
          // RecognitionDisabled;RecognitionBasic;RecognitionCorrelation;RecognitionPosition
          string allMode = std::string(sBuffer);
          regex modePosition(".*RecognitionPosition.*");
          // regex modeBasic("RecognitionBasic");

          if (regex_match(allMode, modePosition)) {
            // Let's activate patch recognition
            cEC = I1_SetOption(dev, I1_PATCH_RECOGNITION_KEY, I1_PATCH_RECOGNITION_POSITION);
            cEC = I1_SetOption(dev, I1_NUMBER_OF_PATCHES_PER_LINE, *Nan::Utf8String(To<String>(patchCount).ToLocalChecked()));
          } else  {
            cEC = I1_SetOption(dev, I1_PATCH_RECOGNITION_KEY, I1_PATCH_RECOGNITION_BASIC);
          }
        }

        /** Illumination is filter M0, M1, M2.
         * While capturing, spectro made reading for all mode but we pick result from filter index
         * (In fact we could return all three mode but for now we have to choose wich one at start)
         */
        Local<Value> illumination = Nan::Get(options, New("illumination").ToLocalChecked()).ToLocalChecked();
        char * illuminationValue = *Nan::Utf8String(To<String>(illumination).ToLocalChecked());

        if (illumination != Null()) {
          if (strcmp ("M1", illuminationValue) == 0 || strcmp ("M2", illuminationValue) == 0) {
            // Set index to M0 to check if first row is well read
            cEC = I1_SetOption(dev, I1_RESULT_INDEX_KEY, I1_ILLUMINATION_CONDITION_M0);

            // Set dual mode
            if (mode == I1_DUAL_REFLECTANCE_SCAN) {
              cEC = I1_SetOption(dev, I1_ON_MEASUREMENT_SUCCESS_NO_LED_INDICATION, I1_YES);
              cEC = I1_SetOption(dev, I1_SCAN_DIRECTION_KEY, I1_SCAN_DIRECTION_FORWARD);
            } else {
              // We won't use the dual mode
              cEC = I1_SetOption(dev, I1_RESULT_INDEX_KEY, illuminationValue);
            }
          }
        } else {
          // Default set to M0
          cEC = I1_SetOption(dev, I1_RESULT_INDEX_KEY, I1_ILLUMINATION_CONDITION_M0);
        }
      }

      // ————— TRIGGER MEASUREMENT —————

      cEC = I1_TriggerMeasurement(dev);
      // PrintMeasurementConditions(dev);


      // ————— TRIGGER MEASUREMENT —————

      I1_Integer nrOfSamples = I1_GetNumberOfAvailableSamples(dev);

      // SECOND MEASUREMENT FOR TWO WAY SCAN
      if (mode == I1_DUAL_REFLECTANCE_SCAN) {
        if (patchNumber != nrOfSamples) {
          cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_MEASUREMENT_FAILED);
        } else {
          // determine scan direction of user to set the correct blue indicator led for backward scan
          cEC = I1_GetOption(dev, I1_LAST_SCAN_DIRECTION_KEY, sBuffer, &sBufferLength);
          if (std::string(sBuffer) == std::string(I1_LAST_SCAN_RIGHT_TO_LEFT)) {
            cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_WAIT_FOR_SCAN_RIGHT);

          } else if (std::string(sBuffer) == std::string(I1_LAST_SCAN_LEFT_TO_RIGHT)) {
            cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_WAIT_FOR_SCAN_LEFT);

          } else {
            // we should never get here
            cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_WAIT_FOR_SCAN);
          }

          // second measurement is done with UV Led
          cEC = I1_SetOption(dev, I1_SCAN_DIRECTION_KEY, I1_SCAN_DIRECTION_BACKWARD);

          WaitForButton(dev);
          cEC = I1_TriggerMeasurement(dev);

          // Set correct index to finally get the M1 \ M2 values
          Local<Value> illumination = Nan::Get(options, New("illumination").ToLocalChecked()).ToLocalChecked();
          char * illuminationValue = *Nan::Utf8String(To<String>(illumination).ToLocalChecked());
          cEC = I1_SetOption(dev, I1_RESULT_INDEX_KEY, illuminationValue);
          nrOfSamples = I1_GetNumberOfAvailableSamples(dev);

          if (patchNumber != nrOfSamples) {
            cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_MEASUREMENT_FAILED);
          } else {
            cEC = I1_SetOption(dev, I1_INDICATOR_LED_KEY, I1_INDICATOR_LED_MEASUREMENT_SUCCEEDED);
          }
        }
      }

      for (I1_Integer i = 0; i < nrOfSamples; ++i) {
        Local<Object> details = New<Object>();

        // ————— Get Spectral Values —————
        cEC = I1_GetSpectrum(dev, &spectrum[0], i);
        std::stringstream ss;
        std::stringstream sss;

        for (size_t i = 0; i < spectrum.size(); ++i) {
          if (i != 0) ss << ",";
          ss << spectrum[i];
        }

        // All spectrum value separated by comma
        Nan::Set(details, New("spectrum").ToLocalChecked(), New(ss.str()).ToLocalChecked());

        // ————— Get LAB —————
        cEC = I1_SetOption(dev, COLOR_SPACE_KEY, COLOR_SPACE_CIELab);
        cEC = I1_GetTriStimulus(dev, tristimulus, i);
        Nan::Set(details, New("lab.l").ToLocalChecked(), New(tristimulus[0]));
        Nan::Set(details, New("lab.a").ToLocalChecked(), New(tristimulus[1]));
        Nan::Set(details, New("lab.b").ToLocalChecked(), New(tristimulus[2]));

        sss << "LAB : " << tristimulus[0] << ", " << tristimulus[1] << ", " << tristimulus[2];
        Nan::Set(details, New("sss").ToLocalChecked(), New(sss.str()).ToLocalChecked());

        // ————— Get XYZ —————
        cEC = I1_SetOption(dev, COLOR_SPACE_KEY, COLOR_SPACE_CIEXYZ);
        cEC = I1_GetTriStimulus(dev, tristimulus, i);
        Nan::Set(details, New("xyz.x").ToLocalChecked(), New(tristimulus[0]));
        Nan::Set(details, New("xyz.y").ToLocalChecked(), New(tristimulus[1]));
        Nan::Set(details, New("xyz.z").ToLocalChecked(), New(tristimulus[2]));

        // ————— Get LCh —————
        cEC = I1_SetOption(dev, COLOR_SPACE_KEY, COLOR_SPACE_CIELCh);
        cEC = I1_GetTriStimulus(dev, tristimulus, i);
        Nan::Set(details, New("lch.l").ToLocalChecked(), New(tristimulus[0]));
        Nan::Set(details, New("lch.c").ToLocalChecked(), New(tristimulus[1]));
        Nan::Set(details, New("lch.h").ToLocalChecked(), New(tristimulus[2]));

        // ————— Get Luv —————
        cEC = I1_SetOption(dev, COLOR_SPACE_KEY, COLOR_SPACE_CIELCh);
        cEC = I1_GetTriStimulus(dev, tristimulus, i);
        Nan::Set(details, New("luv.l").ToLocalChecked(), New(tristimulus[0]));
        Nan::Set(details, New("luv.u").ToLocalChecked(), New(tristimulus[1]));
        Nan::Set(details, New("luv.v").ToLocalChecked(), New(tristimulus[2]));

        // ————— Get RGB preview —————
        cEC = I1_SetOption(dev, COLOR_SPACE_KEY, COLOR_SPACE_RGB);
        cEC = I1_GetTriStimulus(dev, tristimulus, i);
        Nan::Set(details, New("rgb.r").ToLocalChecked(), New(tristimulus[0]));
        Nan::Set(details, New("rgb.g").ToLocalChecked(), New(tristimulus[1]));
        Nan::Set(details, New("rgb.b").ToLocalChecked(), New(tristimulus[2]));

        Nan::Set(colors, New(i), details);
      }

      onSuccess(onSuccessCallback, colors);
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
