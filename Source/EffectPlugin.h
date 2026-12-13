//
//  EffectPlugin.h
//  MyEffect Plugin Header File
//
//  Used to declare objects and data structures used by the plugin.
//

#pragma once

// Directory scanned by the standalone app's simulated-input file player.
// The harness searches for this directory from the executable and its parents,
// so the same setting works for Visual Studio, Xcode and CMake builds.
inline constexpr const char* standaloneAudioFileDirectory = "Tests";

#include <dsp.h>
using namespace DSP;

#include "EffectExtra.h"

class MyEffect : public DSP::Effect
{
public:
    MyEffect();     // constructor (initialise variables, etc.)
    ~MyEffect();    // destructor (clean up, free memory, etc.)

    void setSampleRate(float sampleRate){ stk::Stk::setSampleRate(sampleRate); }
    float getSampleRate() const { return stk::Stk::sampleRate(); };
    
    void process(const float** inputBuffers, float** outputBuffers, int numSamples);
    
    void presetLoaded(int iPresetNum, const char *sPresetName);
    void optionChanged(int iOptionMenu, int iItem);
    void buttonPressed(int iButton);

    // --- Marcus: Echo effects and LPF filters for left and right channels ---
private:
    static const int kMax = 96000; // 2 seconds of audio at 48 KHz 
    float echoL[kMax] = {};  // the left echo's memory
    float echoR[kMax] = {}; // the right echo's memory
    int writeIndex = 0; // where we write next
    ResoFilter filterL; // low pass filter for left channel
    ResoFilter filterR; // low pass filter for right channel

    //--- Alec: Slice buffer memory ---

    static const int sliceBufferSize = 96000;
    float capturedSliceLeft[sliceBufferSize] = {};
    float capturedSliceRight[sliceBufferSize] = {};
    int sliceLenghtInSamples = 0;
    int capturePosition = 0;
    int playbackPosition = 0;
    int repeatCount = 0;
    bool isCapturingSlice = false;
    bool hasCapturedSlice = false;
    // --- Marcus: LFO: where we are in the sine wave ---
    float lfoPhase = 0.0f;


};
