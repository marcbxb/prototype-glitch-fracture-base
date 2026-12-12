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
    MyEffect();

    void setSampleRate(float sampleRate)
    {
        stk::Stk::setSampleRate(sampleRate);
    }

    float getSampleRate() const
    {
        return stk::Stk::sampleRate();
    }

    void process(const float** inputBuffers, float** outputBuffers, int numSamples) override;

private:
    static constexpr int echoBufferSize = 2 * 192000;
    static constexpr int sliceBufferSize = 192000;

    float echoLeft[echoBufferSize] = {};
    float echoRight[echoBufferSize] = {};
    float capturedSliceLeft[sliceBufferSize] = {};
    float capturedSliceRight[sliceBufferSize] = {};

    int echoWritePosition = 0;
    int currentEchoDelaySamples = -1;
    float echoFadeGain = 1.0f;
    int sliceLengthInSamples = 0;
    int capturePosition = 0;
    int playbackPosition = 0;
    bool isCapturingSlice = false;
    bool hasCapturedSlice = false;
    LPF leftFilter;
    LPF rightFilter;
};
