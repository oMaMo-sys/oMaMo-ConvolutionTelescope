# CI report
- result: success
- branch: setup/ci-pipeline
- commit: c0374be9e0bb629ef646a63e02dc845ce4ffa2da
- run: https://github.com/oMaMo-sys/oMaMo-ConvolutionTelescope/actions/runs/50790498969
- time: 2026-12-21T11:33:07Z

## Compiler errors
```
```
## logs/1-configure.log (last 120 lines)
```
-- The C compiler identification is AppleClang 21.0.0.21000101
-- The CXX compiler identification is AppleClang 21.0.0.21000101
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring juceaide
-- Building juceaide
-- Exporting juceaide
-- Testing juceaide
-- Finished setting up juceaide
-- Performing Test CMAKE_HAVE_LIBC_PTHREAD
-- Performing Test CMAKE_HAVE_LIBC_PTHREAD - Success
-- Found Threads: TRUE
-- oMaMo-ConvolutionTelescope v0.1.0 configured
-- Configuring done (70.3s)
-- Generating done (0.1s)
-- Build files have been written to: /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build
```
## logs/2-build.log (last 120 lines)
```
      |                       ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-aat-layout.cc:217:10: note: in instantiation of member function 'AAT::mortmorx<AAT::morx, AAT::ExtendedTypes, 1836020344>::compile_flags' requested here
  217 |     morx.compile_flags (mapper, map);
      |          ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:179:11: note: explicitly cast the pointer to silence this warning
  179 |   memcpy (obj, std::addressof (Null (Type)), sizeof (*obj));
      |           ^
      |           (void*)
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:179:11: warning: first argument in call to 'memcpy' is a pointer to non-trivially copyable type 'OT::VariationSelectorRecord' [-Wnontrivial-memcall]
  179 |   memcpy (obj, std::addressof (Null (Type)), sizeof (*obj));
      |           ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:186:38: note: in instantiation of function template specialization 'Crap<OT::VariationSelectorRecord>' requested here
  186 |   static Type & get_crap () { return Crap<Type> (); }
      |                                      ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/OT/Var/VARC/../../../hb-open-type.hh:722:37: note: in instantiation of member function 'CrapHelper<OT::VariationSelectorRecord>::get_crap' requested here
  722 |     if (unlikely (i >= len)) return Crap (Type);
      |                                     ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:188:38: note: expanded from macro 'Crap'
  188 | #define Crap(Type) CrapHelper<Type>::get_crap ()
      |                                      ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-ot-cmap-table.hh:1328:26: note: in instantiation of member function 'OT::ArrayOf<OT::VariationSelectorRecord, OT::IntType<unsigned int>>::operator[]' requested here
 1328 |       c->add_link (record[j].defaultUVS, obj_indices[i].first);
      |                          ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:179:11: note: explicitly cast the pointer to silence this warning
  179 |   memcpy (obj, std::addressof (Null (Type)), sizeof (*obj));
      |           ^
      |           (void*)
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:179:11: warning: first argument in call to 'memcpy' is a pointer to non-trivially copyable type 'OT::IndexSubtableRecord' [-Wnontrivial-memcall]
  179 |   memcpy (obj, std::addressof (Null (Type)), sizeof (*obj));
      |           ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:186:38: note: in instantiation of function template specialization 'Crap<OT::IndexSubtableRecord>' requested here
  186 |   static Type & get_crap () { return Crap<Type> (); }
      |                                      ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-vector.hh:159:14: note: in instantiation of member function 'CrapHelper<OT::IndexSubtableRecord>::get_crap' requested here
  159 |       return Crap (Type);
      |              ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:188:38: note: expanded from macro 'Crap'
  188 | #define Crap(Type) CrapHelper<Type>::get_crap ()
      |                                      ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/OT/Color/CBDT/CBDT.hh:607:66: note: in instantiation of member function 'hb_vector_t<OT::IndexSubtableRecord>::operator[]' requested here
  607 |       IndexSubtableRecord* record = c->serializer->embed (records[i]);
      |                                                                  ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_graphics/fonts/harfbuzz/hb-null.hh:179:11: note: explicitly cast the pointer to silence this warning
  179 |   memcpy (obj, std::addressof (Null (Type)), sizeof (*obj));
      |           ^
      |           (void*)
[ 35%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_events/juce_events.mm.o
2 warnings generated.
[ 37%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_core/juce_core_CompilationTime.cpp.o
[ 38%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_core/juce_core.mm.o
[ 40%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_data_structures/juce_data_structures.mm.o
[ 41%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_core/juce_core_CompilationTime.cpp.o
[ 43%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_core/juce_core.mm.o
[ 44%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_audio_basics/juce_audio_basics.mm.o
20 warnings generated.
[ 46%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_audio_formats/juce_audio_formats.mm.o
[ 47%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_data_structures/juce_data_structures.mm.o
[ 49%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_audio_devices/juce_audio_devices.mm.o
[ 50%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_audio_basics/juce_audio_basics.mm.o
[ 52%] Building CXX object CMakeFiles/RenderTest.dir/_deps/juce-src/modules/juce_dsp/juce_dsp.mm.o
[ 53%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_audio_utils/juce_audio_utils.mm.o
[ 55%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_audio_formats/juce_audio_formats.mm.o
[ 56%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_audio_devices/juce_audio_devices.mm.o
[ 58%] Linking CXX executable RenderTest_artefacts/Release/RenderTest
[ 58%] Built target RenderTest
[ 59%] Building CXX object CMakeFiles/ConvolutionTelescope.dir/_deps/juce-src/modules/juce_dsp/juce_dsp.mm.o
[ 61%] Linking CXX static library "ConvolutionTelescope_artefacts/Release/libConvolution Telescope FIR_SharedCode.a"
[ 61%] Built target ConvolutionTelescope
[ 64%] Generating ConvolutionTelescope_artefacts/JuceLibraryCode/ConvolutionTelescope_VST3/PkgInfo
[ 64%] Generating ConvolutionTelescope_artefacts/JuceLibraryCode/ConvolutionTelescope_AU/PkgInfo
[ 67%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AAX_utils.cpp.o
[ 68%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_Standalone.cpp.o
[ 68%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_ARA.cpp.o
[ 70%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AAX_utils.cpp.o
[ 71%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_ARA.cpp.o
[ 74%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_Standalone.cpp.o
[ 74%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_Unity.cpp.o
[ 76%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_Unity.cpp.o
[ 77%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AAX.mm.o
[ 79%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AAX.mm.o
[ 80%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AU_1.mm.o
[ 82%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AU_2.mm.o
[ 85%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AU_1.mm.o
[ 85%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AUv3.mm.o
[ 86%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_LV2.mm.o
[ 88%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST2.mm.o
[ 89%] Building CXX object CMakeFiles/ConvolutionTelescope_VST3.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST3.mm.o
[ 91%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AU_2.mm.o
[ 92%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_AUv3.mm.o
[ 94%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_LV2.mm.o
[ 95%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST2.mm.o
[ 97%] Building CXX object CMakeFiles/ConvolutionTelescope_AU.dir/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST3.mm.o
In file included from /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST3.mm:35:
In file included from /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_plugin_client/juce_audio_plugin_client_VST3.cpp:51:
In file included from /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/juce_VST3Headers.h:153:
In file included from /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/VST3_SDK/base/source/fstring.cpp:41:
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/VST3_SDK/pluginterfaces/base/fvariant.h:51:31: warning: first argument in call to 'memset' is a pointer to non-trivially copyable type 'Steinberg::FVariant' [-Wnontrivial-memcall]
   51 |         inline FVariant () { memset (this, 0, sizeof (FVariant)); }
      |                                      ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/VST3_SDK/pluginterfaces/base/fvariant.h:51:31: note: explicitly cast the pointer to silence this warning
   51 |         inline FVariant () { memset (this, 0, sizeof (FVariant)); }
      |                                      ^
      |                                      (void*)
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/VST3_SDK/pluginterfaces/base/fvariant.h:260:10: warning: first argument in call to 'memset' is a pointer to non-trivially copyable type 'Steinberg::FVariant' [-Wnontrivial-memcall]
  260 |         memset (this, 0, sizeof (FVariant));
      |                 ^
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/_deps/juce-src/modules/juce_audio_processors/format_types/VST3_SDK/pluginterfaces/base/fvariant.h:260:10: note: explicitly cast the pointer to silence this warning
  260 |         memset (this, 0, sizeof (FVariant));
      |                 ^
      |                 (void*)
[ 98%] Linking CXX CFBundle shared module "ConvolutionTelescope_artefacts/Release/AU/Convolution Telescope FIR.component/Contents/MacOS/Convolution Telescope FIR"
2 warnings generated.
[100%] Linking CXX CFBundle shared module "ConvolutionTelescope_artefacts/Release/VST3/Convolution Telescope FIR.vst3/Contents/MacOS/Convolution Telescope FIR"
[100%] Built target ConvolutionTelescope_AU
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/ConvolutionTelescope_artefacts/Release/VST3/Convolution Telescope FIR.vst3: code has no resources but signature indicates they must be present
-- Replacing invalid signature with ad-hoc signature
/Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/ConvolutionTelescope_artefacts/Release/VST3/Convolution Telescope FIR.vst3: replacing existing signature
removing moduleinfo.json
creating /Users/runner/work/oMaMo-ConvolutionTelescope/oMaMo-ConvolutionTelescope/build/ConvolutionTelescope_artefacts/Release/VST3/Convolution Telescope FIR.vst3/Contents/Resources/moduleinfo.json
[100%] Built target ConvolutionTelescope_VST3
```
## logs/3-render-test.log (last 120 lines)
```
RENDER TEST PASSED
```
## logs/4-pluginval.log (last 120 lines)
```
Num programs: 0
All program names checked
Completed tests in pluginval / Plugin programs
-----------------------------------------------------------------
Starting tests in: pluginval / Editor...
Completed tests in pluginval / Editor
-----------------------------------------------------------------
Starting tests in: pluginval / Open editor whilst processing...
Completed tests in pluginval / Open editor whilst processing
-----------------------------------------------------------------
Starting tests in: pluginval / Audio processing...
Testing with sample rate [44100] and block size [64]
Testing with sample rate [44100] and block size [128]
Testing with sample rate [44100] and block size [256]
Testing with sample rate [44100] and block size [512]
Testing with sample rate [44100] and block size [1024]
Testing with sample rate [48000] and block size [64]
Testing with sample rate [48000] and block size [128]
Testing with sample rate [48000] and block size [256]
Testing with sample rate [48000] and block size [512]
Testing with sample rate [48000] and block size [1024]
Testing with sample rate [96000] and block size [64]
Testing with sample rate [96000] and block size [128]
Testing with sample rate [96000] and block size [256]
Testing with sample rate [96000] and block size [512]
Testing with sample rate [96000] and block size [1024]
Completed tests in pluginval / Audio processing
-----------------------------------------------------------------
Starting tests in: pluginval / Non-releasing audio processing...
Testing with sample rate [44100] and block size [64]
Testing with sample rate [44100] and block size [128]
Testing with sample rate [44100] and block size [256]
Testing with sample rate [44100] and block size [512]
Testing with sample rate [44100] and block size [1024]
Testing with sample rate [48000] and block size [64]
Testing with sample rate [48000] and block size [128]
Testing with sample rate [48000] and block size [256]
Testing with sample rate [48000] and block size [512]
Testing with sample rate [48000] and block size [1024]
Testing with sample rate [96000] and block size [64]
Testing with sample rate [96000] and block size [128]
Testing with sample rate [96000] and block size [256]
Testing with sample rate [96000] and block size [512]
Testing with sample rate [96000] and block size [1024]
Completed tests in pluginval / Non-releasing audio processing
-----------------------------------------------------------------
Starting tests in: pluginval / Plugin state...
Completed tests in pluginval / Plugin state
-----------------------------------------------------------------
Starting tests in: pluginval / Plugin state restoration...
Completed tests in pluginval / Plugin state restoration
-----------------------------------------------------------------
Starting tests in: pluginval / Automation...
Testing with sample rate [44100] and block size [64] and sub-block size [32]
Testing with sample rate [44100] and block size [128] and sub-block size [32]
Testing with sample rate [44100] and block size [256] and sub-block size [32]
Testing with sample rate [44100] and block size [512] and sub-block size [32]
Testing with sample rate [44100] and block size [1024] and sub-block size [32]
Testing with sample rate [48000] and block size [64] and sub-block size [32]
Testing with sample rate [48000] and block size [128] and sub-block size [32]
Testing with sample rate [48000] and block size [256] and sub-block size [32]
Testing with sample rate [48000] and block size [512] and sub-block size [32]
Testing with sample rate [48000] and block size [1024] and sub-block size [32]
Testing with sample rate [96000] and block size [64] and sub-block size [32]
Testing with sample rate [96000] and block size [128] and sub-block size [32]
Testing with sample rate [96000] and block size [256] and sub-block size [32]
Testing with sample rate [96000] and block size [512] and sub-block size [32]
Testing with sample rate [96000] and block size [1024] and sub-block size [32]
Completed tests in pluginval / Automation
-----------------------------------------------------------------
Starting tests in: pluginval / Editor Automation...
Completed tests in pluginval / Editor Automation
-----------------------------------------------------------------
Starting tests in: pluginval / Automatable Parameters...
Completed tests in pluginval / Automatable Parameters
-----------------------------------------------------------------
Starting tests in: pluginval / Parameters...
Completed tests in pluginval / Parameters
-----------------------------------------------------------------
Starting tests in: pluginval / Background thread state...
Completed tests in pluginval / Background thread state
-----------------------------------------------------------------
Starting tests in: pluginval / Parameter thread safety...
Completed tests in pluginval / Parameter thread safety
-----------------------------------------------------------------
Starting tests in: pluginval / auval...
Completed tests in pluginval / auval
-----------------------------------------------------------------
Starting tests in: pluginval / vst3 validator...
INFO: Skipping vst3 validator as validator path hasn't been set
Completed tests in pluginval / vst3 validator
-----------------------------------------------------------------
Starting tests in: pluginval / Basic bus...
Completed tests in pluginval / Basic bus
-----------------------------------------------------------------
Starting tests in: pluginval / Listing available buses...
Inputs:
	Named layouts: Mono, Stereo
	Discrete layouts: Discrete #1
Outputs:
	Named layouts: Mono, Stereo
	Discrete layouts: Discrete #1
Main bus num input channels: 2
Main bus num output channels: 2
Completed tests in pluginval / Listing available buses
-----------------------------------------------------------------
Starting tests in: pluginval / Enabling all buses...
Completed tests in pluginval / Enabling all buses
-----------------------------------------------------------------
Starting tests in: pluginval / Disabling non-main busses...
Completed tests in pluginval / Disabling non-main busses
-----------------------------------------------------------------
Starting tests in: pluginval / Restoring default layout...
Main bus num input channels: 2
Main bus num output channels: 2
Completed tests in pluginval / Restoring default layout
-----------------------------------------------------------------
Starting tests in: pluginval / Fuzz parameters...
Completed tests in pluginval / Fuzz parameters
SUCCESS
```
## logs/5-auval.log (last 120 lines)
```
    PASS

TESTING HOST CALLBACKS
    PASS

* * PASS
--------------------------------------------------
PUBLISHED PARAMETER INFO:

# # # 2 Global Scope Parameters:
Parameter ID:108124
Name: Mix
Parameter Type: Generic
Values: Minimum = 0.0, Default = 100.0, Maximum = 100.0
Flags: Values Have Strings, High Resolution, Can Ramp, Readable, Writable 
  -parameter PASS

Parameter ID:1141971201
Name: Output
Parameter Type: Generic
Values: Minimum = -24.0, Default = 0.0, Maximum = 12.0
Flags: Values Have Strings, High Resolution, Can Ramp, Readable, Writable 
  -parameter PASS

Testing that parameters retain value across reset and initialization
  PASS

* * PASS
--------------------------------------------------
FORMAT TESTS:

Reported Channel Capabilities (explicit):
      [1, 1]  [2, 2]  

Input/Output Channel Handling:
1-1   1-2   1-4   1-5   1-6   1-7   1-8   2-2   2-4   2-5   2-6   2-7   2-8   4-4   4-5   5-5   6-6   7-7   8-8
X                                         X                                                                       

# # AudioChannelLayouts (5), Input Scope:
ChannelLayout is Writable: T
The Unit publishes the following Channel Layouts:
  0x640001, 0x650002, 0x660002, 0x670002, 0x6A0002, 

Is Audio Channel Layout Available:
Mono    Stereo  Binau.  AU_4    Ambi.   AU_5    AU_5_0  AU_6    AU_6_0  AU_7_0  AU_7_0F AU_8    AU_5_1  AU_6_1  AU_7_1  AU_7_1F 
X       X       X                                                                                                               

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x640001, Success - did not reset format with mis-matched layout

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x650002, Successsful

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x6A0002, Successsful

# # AudioChannelLayouts (5), Output Scope:
ChannelLayout is Writable: T
The Unit publishes the following Channel Layouts:
  0x640001, 0x650002, 0x660002, 0x670002, 0x6A0002, 

Is Audio Channel Layout Available:
Mono    Stereo  Binau.  AU_4    Ambi.   AU_5    AU_5_0  AU_6    AU_6_0  AU_7_0  AU_7_0F AU_8    AU_5_1  AU_6_1  AU_7_1  AU_7_1F 
X       X       X                                                                                                               

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x640001, Success - did not reset format with mis-matched layout

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x650002, Successsful

Current Format:AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Current Format Tag = 0x650002, New Format Tag = 0x6A0002, Successsful

* * PASS
--------------------------------------------------
RENDER TESTS:

Input Format: AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Output Format: AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
Render Test at 512 frames
Slicing Render Test at 64 frames
  PASS


Render Test at 64 frames, sample rate: 22050 Hz
Render Test at 137 frames, sample rate: 96000 Hz
Render Test at 4096 frames, sample rate: 48000 Hz
Render Test at 4096 frames, sample rate: 192000 Hz
Render Test at 4096 frames, sample rate: 11025 Hz
Render Test at 512 frames, sample rate: 44100 Hz
  PASS

1 Channel Test:
Render Test at 512 frames
  PASS

Checking connection semantics:
Connection format:
AudioStreamBasicDescription:  2 ch,  44100 Hz, Float32, deinterleaved
  PASS

Bad Max Frames - Render should fail
  PASS

Checking parameter setting
Using AudioUnitSetParameter
Using AudioUnitScheduleParameter
  PASS

Checking ramped parameter scheduling
  PASS

Test MIDI
  PASS

* * PASS
--------------------------------------------------
AU VALIDATION SUCCEEDED.
--------------------------------------------------
```
