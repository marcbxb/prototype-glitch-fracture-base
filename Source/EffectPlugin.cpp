//
//  EffectPlugin.cpp
//  MyEffect Plugin Source Code
//
//  Used to define the bodies of functions used by the plugin, as declared in EffectPlugin.h.
//

#include "EffectPlugin.h"

#include <cmath>

MyEffect::MyEffect()
{
    parameters = {
        Dial("Slice Length", 0.05f, 1.0f, 0.25f),
        Dial("Dry/Wet", 0.0f, 1.0f, 0.5f),
        Dial("Cutoff (0-1)", 0.0f, 1.0f, 0.667f),
        Dial("Echo Time", 0.01f, 1.0f, 0.25f),
        Dial("Echo Level", 0.0f, 1.0f, 0.5f),
    };

    presets = {
        { "Clean", { 0.25f, 0.5f, 1.0f, 0.25f, 0.05f } },
        { "Dark Echo", { 0.25f, 0.7f, 0.534f, 0.4f, 0.8f } },
        { "Stutter", { 0.1f, 1.0f, 1.0f, 0.1f, 0.3f } },
    };
}

void MyEffect::process(const float** inputBuffers, float** outputBuffers, int numSamples)
{
    const float* input[2] = { inputBuffers[0], inputBuffers[1] };
    float* output[2] = { outputBuffers[0], outputBuffers[1] };

    const float sliceLengthSeconds = parameters[0];
    const float dryWetMix = parameters[1];
    const float cutoffPosition = parameters[2];
    const float echoTimeSeconds = parameters[3];
    const float echoLevel = parameters[4];
    const float sampleRate = getSampleRate();
    const float minimumCutoffHz = 20.0f;
    const float maximumCutoffHz = sampleRate * 0.49f < 20000.0f
                                      ? sampleRate * 0.49f
                                      : 20000.0f;
    const float cutoffHz = minimumCutoffHz
                         * std::pow(maximumCutoffHz / minimumCutoffHz, cutoffPosition);
    int requestedEchoDelaySamples = static_cast<int>(sampleRate * echoTimeSeconds);
    if (requestedEchoDelaySamples < 0)
        requestedEchoDelaySamples = 0;
    if (requestedEchoDelaySamples >= echoBufferSize)
        requestedEchoDelaySamples = echoBufferSize - 1;

    int echoFadeLengthSamples = static_cast<int>(sampleRate * 0.01f);
    if (echoFadeLengthSamples < 1)
        echoFadeLengthSamples = 1;
    const float echoFadeStep = 1.0f / echoFadeLengthSamples;

    if (currentEchoDelaySamples < 0)
        currentEchoDelaySamples = requestedEchoDelaySamples;

    int requestedSliceLength = static_cast<int>(sliceLengthSeconds * sampleRate);
    if (requestedSliceLength < 1)
        requestedSliceLength = 1;
    if (requestedSliceLength > sliceBufferSize)
        requestedSliceLength = sliceBufferSize;

    if (requestedSliceLength != sliceLengthInSamples)
    {
        sliceLengthInSamples = requestedSliceLength;
        capturePosition = 0;
        playbackPosition = 0;
        isCapturingSlice = true;
        hasCapturedSlice = false;
    }

    leftFilter.setCutoff(cutoffHz);
    rightFilter.setCutoff(cutoffHz);

    while (numSamples-- > 0)
    {
        const float inputLeft = *input[0]++;
        const float inputRight = *input[1]++;
        float& outputLeft = *output[0]++;
        float& outputRight = *output[1]++;

        const bool capturingCurrentSample = isCapturingSlice;
        if (capturingCurrentSample)
        {
            capturedSliceLeft[capturePosition] = inputLeft;
            capturedSliceRight[capturePosition] = inputRight;
            ++capturePosition;

            if (capturePosition >= sliceLengthInSamples)
            {
                isCapturingSlice = false;
                hasCapturedSlice = true;
                playbackPosition = 0;
            }
        }

        float sliceInputLeft = inputLeft;
        float sliceInputRight = inputRight;
        if (!capturingCurrentSample && hasCapturedSlice)
        {
            sliceInputLeft = capturedSliceLeft[playbackPosition];
            sliceInputRight = capturedSliceRight[playbackPosition];
            ++playbackPosition;
            if (playbackPosition >= sliceLengthInSamples)
                playbackPosition = 0;
        }

        const float filteredLeft = leftFilter.tick(sliceInputLeft);
        const float filteredRight = rightFilter.tick(sliceInputRight);

        if (requestedEchoDelaySamples != currentEchoDelaySamples)
        {
            echoFadeGain -= echoFadeStep;
            if (echoFadeGain <= 0.0f)
            {
                echoFadeGain = 0.0f;
                currentEchoDelaySamples = requestedEchoDelaySamples;
            }
        }
        else if (echoFadeGain < 1.0f)
        {
            echoFadeGain += echoFadeStep;
            if (echoFadeGain > 1.0f)
                echoFadeGain = 1.0f;
        }

        int echoReadPosition = echoWritePosition - currentEchoDelaySamples;
        if (echoReadPosition < 0)
            echoReadPosition += echoBufferSize;

        const float delayedLeft = echoLeft[echoReadPosition];
        const float delayedRight = echoRight[echoReadPosition];
        echoLeft[echoWritePosition] = filteredLeft;
        echoRight[echoWritePosition] = filteredRight;

        const float processedLeft = filteredLeft + delayedLeft * echoLevel * echoFadeGain;
        const float processedRight = filteredRight + delayedRight * echoLevel * echoFadeGain;

        if (capturingCurrentSample)
        {
            outputLeft = inputLeft;
            outputRight = inputRight;
        }
        else
        {
            outputLeft = inputLeft * (1.0f - dryWetMix) + processedLeft * dryWetMix;
            outputRight = inputRight * (1.0f - dryWetMix) + processedRight * dryWetMix;
        }

        ++echoWritePosition;
        if (echoWritePosition >= echoBufferSize)
            echoWritePosition = 0;
    }
}
