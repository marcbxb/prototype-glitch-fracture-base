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
        Toggle("Capture", false), Dial("Slice Length", 0.05f, 1.0f, 0.25f),
        Dial("Dry/Wet" , 0.0f, 1.0f, 0.5f),
        Dial("Cutoff", 20.0f, 20000.0f, 2000.0f),
        Dial("Echo Time", 0.01f, 1.0f, 0.25f),
		Dial("Echo Level", 0.0f, 1.0f, 0.5f),

    };

    presets = {
        { "Clean", { 0, 0.25f, 0.5f, 20000.0f, 0.25f, 0.05f } },
        { "Dark Echo", { 0, 0.25f, 0.7f, 800.0f, 0.4f, 0.8f } },
        { "Stutter", { 1, 0.1f, 1.0f, 20000.0f, 0.1f, 0.3f } },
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
    
          bool capture = parameters[0] > 0.5f;
          float sliceLength = parameters[1];
          float dryWet = parameters[2];
          float cutoff = parameters[3];
          float echoTime = parameters[4];
          float echoLevel = parameters[5];
          float fs = getSampleRate();
          filterL.setCutoff(cutoff);
          filterR.setCutoff(cutoff);
    
    while(numSamples--)
    {
        // input / output samples
        float   in0 = *input[0]++,    in1 = *input[1]++; 
        float &out0 = *output[0]++, &out1 = *output[1]++;
        
        // Add your effect processing here
		float f0 = filterL.tick(in0);  // left, filtered
		float f1 = filterR.tick(in1);  // right, filtered

        int delaySamples = fs * echoTime; // 1. seconds -> samples
        int readIndex = writeIndex - delaySamples; 
        if (readIndex < 0) readIndex += kMax; // 2. wrap -> around
        float delayed = echoL[readIndex];
        echoL[writeIndex] = f0; // 3. what do we store ? - left
        out0 = f0 + delayed * echoLevel; // 4. original + quiet echo - left
       
        
        float delayedR = echoR[readIndex]; // right
        echoR[writeIndex] = f1; // right
        out1 = f1 + delayedR * echoLevel; // right
        writeIndex++;
        if (writeIndex >= kMax) writeIndex = 0; // 5. when do we loop?
    }
}
