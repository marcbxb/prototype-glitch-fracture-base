//
//  EffectPlugin.cpp
//  MyEffect Plugin Source Code
//
//  Used to define the bodies of functions used by the plugin, as declared in EffectPlugin.h.
//

#include "EffectPlugin.h"

////////////////////////////////////////////////////////////////////////////
// EFFECT - represents the whole effect plugin
////////////////////////////////////////////////////////////////////////////

// Constructor: called when the effect is first created / loaded
MyEffect::MyEffect()
{       
    //==========================================================================
    // PARAMETERS - Use this array to completely specify your UI
    // - tells the system what parameters you want, and how they are controlled
    // - add or remove parameters by adding or removing entries from the list
    // - each control should have an expressive label / caption
    // - controls can be of different types: Dial, Button, Toggle, Slider, or Menu (see definitions)
    // - default ranges are 0.0 to 1.0, but you can specify different ranges for dials and sliders, plus an initial value
    // - for menus, list the oprtions after the menu label: e.g. "one", "two", "three" 
    // - by default, the controls are laid out in a 5x2 grid, but you can also move and size them manually
    //   i.e. add { 50,50,100,100 } to place a 100x100 control at (50,50)
    // - controls can be grouped together by adding them to a group { "Group Name", ... }, which can also be sized and positioned manually

    parameters = {
       Group("Glitch", Control::Size(0, 10, 233, 140),  Dial("Slice Length (s)", 0.05f, 1.0f, 0.25f), // Alec
        Dial("Dry/Wet" , 0.0f, 1.0f, 0.5f), // Alec
        Dial("Repeats", 1.0f, 16.0f, 2.0f)), // Alec
        Group("Filter", Control::Size(233, 10, 233, 140),
        Dial("Cutoff (Hz)", 20.0f, 20000.0f, 2000.0f), // Marcus
        Menu("Type", "Low-Pass", "High-Pass", "Band-Pass"), // Marcus
        Dial("Reso", 0.707f, 5.0f, 0.707f)), // Marcus

        Group("Echo", Control::Size(0, 155, 158, 140), // Marcus
        Dial("Echo Time (s)", 0.01f, 1.0f, 0.25f),
		Dial("Echo Level", 0.0f, 1.0f, 0.5f)),
        Group("Modulation", Control::Size(158, 155, 158, 140),
        Dial ("LFO Rate (Hz)", 0.05f, 10.0f, 1.0f), // Hz: sweeps per second by Marcus
        Dial ("LFO Depth", 0.0f, 0.9f, 0.0f)),
        Group("Distortion", Control::Size(316, 155, 83, 140),
        Dial ("Drive", 1.0f, 10.0f, 1.0f)), // added by Marcu), // 1 = clean, 10 = heavy saturation

    };

    presets = {
        { "Clean", { 0.25f, 0.5f, 2.0f, 20000.0f, 0.0f, 0.707f, 0.25f, 0.05f, 1.0f, 0.0f, 1.0f } },
        { "Dark Echo", { 0.25f, 0.7f, 2.0f, 800.0f, 0.0f, 2.2f, 0.4f, 0.8f, 0.5f, 0.6f, 3.0f } },
        { "Stutter", { 0.1f, 1.0f, 2.0f, 20000.0f, 0.0f, 0.707f, 0.1f, 0.3f, 4.0f, 0.3f, 6.0 } },
    };
}

// Destructor: called when the effect is terminated / unloaded
MyEffect::~MyEffect()
{
    // Put your own additional clean up code here (e.g. free memory)
}

// EVENT HANDLERS: handle different user input (button presses, preset selection, drop menus)

void MyEffect::presetLoaded(int iPresetNum, const char *sPresetName)
{
    // A preset has been loaded, so you could perform setup, such as retrieving parameter values
    // using getParameter and use them to set state variables in the plugin
}

void MyEffect::optionChanged(int iOptionMenu, int iItem)
{
    // An option menu, with index iOptionMenu, has been changed to the entry, iItem
}

void MyEffect::buttonPressed(int iButton)
{
    // A button, with index iButton, has been pressed
}

// Applies audio processing to a buffer of audio
// (inputBuffer contains the input audio, and processed samples should be stored in outputBuffer)
void MyEffect::process(const float** inputBuffers, float** outputBuffers, int numSamples)
{
    const float* input[2]  = { inputBuffers[0],  inputBuffers[1] };
          float* output[2] = { outputBuffers[0], outputBuffers[1] };
    // --- Marcus / Alec ---
          float sliceLength =   parameters[0]; // Alec
          float dryWet =        parameters[1]; // Alec
          int repeats = (int)   (parameters[2] + 0.5f); // Alec
          float cutoff =        parameters[3]; // Marcus
          int filterType = (int)parameters[4]; // Marcus - 0 LP, 1 HP, 2 BP
          float reso =          parameters[5]; // Marcus
          float echoTime =      parameters[6]; // Marcus
          float echoLevel = parameters[7]; // Marcus
          float lfoRate = parameters[8]; // Marcus
          float lfoDepth = parameters[9]; // Marcus
          float drive = parameters[10]; // added by Marcus
          float fs = getSampleRate();

          // --- Alec: New slice whenever Slice Length changes ---
          int sliceSamples = (int)(sliceLength * fs);
          if (sliceSamples < 1) sliceSamples = 1; 
          if (sliceSamples > sliceBufferSize) sliceSamples = sliceBufferSize;

          if (sliceSamples != sliceLenghtInSamples)
          {
              sliceLenghtInSamples = sliceSamples;
              repeatCount = 0;
              capturePosition = 0;
              playbackPosition = 0;
              isCapturingSlice = true;
              hasCapturedSlice = false;

          }
    
    while(numSamples--)
    {
        // input / output samples
        float   in0 = *input[0]++,    in1 = *input[1]++; 
        float &out0 = *output[0]++, &out1 = *output[1]++;
        
        // --- Alec: capture the slice ---
        bool capturingNow = isCapturingSlice; 
        if (capturingNow)
        {
            capturedSliceLeft[capturePosition] = in0;
            capturedSliceRight[capturePosition] = in1;
            capturePosition++;
            if (capturePosition >= sliceLenghtInSamples)
            {
                isCapturingSlice = false;
                hasCapturedSlice = true;
                playbackPosition = 0;
            }
        }
        
        // --- Alec: playback the slice ---
        float s0 = in0;
        float s1 = in1;
        if (!capturingNow && hasCapturedSlice)
        {
            s0 = capturedSliceLeft[playbackPosition];
            s1 = capturedSliceRight[playbackPosition];
            //--- Slice fade featured by Marcus / soften the loop point to stop clicks ----
            int fadeLen = (int)(0.002f * fs); // 2 ms of samples
            if (fadeLen > sliceLenghtInSamples / 2) fadeLen = sliceLenghtInSamples / 2;
            if (fadeLen > 1) fadeLen = 1; // we dont divede by 0
            float fadeIn = (float)playbackPosition / fadeLen;
            float fadeout = (float)(sliceLenghtInSamples - 1 - playbackPosition) / fadeLen; // 0 -> 1at the start
            float fade = fminf(1.0f, fminf(fadeIn, fadeout)); // smalles of the three
            s0 *= fade;
            s1 *= fade;


            playbackPosition++;
            if (playbackPosition >= sliceLenghtInSamples)
            {
                playbackPosition = 0;
                repeatCount++;
                if (repeatCount >= repeats)   // played enough times: grab a fresh slice
                {
                    repeatCount = 0;
                    capturePosition = 0;
                    isCapturingSlice = true;
                    hasCapturedSlice = false;
                }
            }
        }
        // --- Marcus: Filter ----
        float lfo = sinf(lfoPhase); //-1 to +1
        lfoPhase += 2.0f * 3.14159265f * lfoRate / fs; // move along the wave
        if (lfoPhase > 2.0f * 3.14159265f) lfoPhase -= 2.0f * 3.14159265f; // wrap

        float modCutoff = cutoff * (1.0f + lfoDepth * lfo); // sweep around the Cutoff
        if (modCutoff < 20.0f) modCutoff = 20.0f;
        if (modCutoff > 0.45f * fs) modCutoff = 0.45f * fs; // stay safe belof half the sample rate
        filterL.set(filterType, modCutoff, reso, fs);
        filterR.set(filterType, modCutoff, reso, fs);

        float f0 = filterL.tick(s0); // --- left filtered
        float f1 = filterR.tick(s1); // --- right filtered
        // --- Marcus: Distortion: soft clip saturation ---
        f0 = tanhf(f0 * drive) / tanhf(drive); // left
        f1 = tanhf(f1 * drive) / tanhf(drive); // right

        int delaySamples = fs * echoTime; // 1. seconds -> samples
        int readIndex = writeIndex - delaySamples; 
        if (readIndex < 0) readIndex += kMax; // 2. wrap -> around
        float delayed = echoL[readIndex];
        echoL[writeIndex] = f0; // 3. what do we store ? - left
        float wet0 = f0 + delayed * echoLevel; // 4. original + quiet echo - left
       
        
        float delayedR = echoR[readIndex]; // right
        echoR[writeIndex] = f1; // right
        float wet1 = f1 + delayedR * echoLevel; // right
        // --- Alec: Dry/Wet Mix ---
        out0 = in0 * (1.0f - dryWet) + wet0 * dryWet;
        out1 = in1 * (1.0f - dryWet) + wet1 * dryWet;

        writeIndex++;
        if (writeIndex >= kMax) writeIndex = 0; // 5. when do we loop?
    }
}
