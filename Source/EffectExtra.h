//
//  EffectExtra.h
//  Additional Plugin Code
//
//  This file is a workspace for developing new DSP objects or functions to use in your plugin.
//
#pragma once
#include <cmath>


// --- Marcus: resonant multi-mode filter (biquad, rbj "Audio EQ Cookbook") ---
// one object channel. type: 0 = low-pass, 1 = high - pass, 2 = band pass

class ResoFilter
{
public:
    void set(int type, float cutoff, float Q, float fs)
    {
        // make sure to keep values safe so the filter doesn't blow up
        if (cutoff < 20.0f) cutoff = 20.0f;
        if (cutoff > 0.45f * fs) cutoff = 0.45f * fs;
        if (Q < 0.5f) Q = 0.5f;

        float w0 = 2.0f * 3.14159265f * cutoff / fs; // cutoff as angle
        float cosw = cosf(w0);
        float alpha = sinf(w0) / (2.0f * Q); // bigger Q = shaper peak

        if (type == 1) // high-pass
        {
            b0 = (1.0f + cosw) / 2.0f;
            b1 = -(1.0f + cosw);
            b2 = (1.0f + cosw) / 2.0f;
        }
        else if (type == 2) // band-pass
        {
            b0 = alpha;
            b1 = 0.0f;
            b2 = -alpha;
        }

        else  // low-pass
        {
            b0 = (1.f - cosw) / 2.0f;
            b1 = 1.0f - cosw;
            b2 = (1.0f - cosw) / 2.0f;
        }
        a1 = -2.f * cosw;
        a2 = 1.0f - alpha;

        float a0 = 1.0f + alpha; // scale everything by a0
        b0 /= a0; b1 /= a0; b2 /= a0;
        a1 /= a0; a2 /= a0;
    }
    float tick(float x)
    {
        float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
        x2 = x1; x1 = x; // remember the last 2 inputs
        y2 = y1; y1 = y; // remember the last 2 outputs
        return y;
    }

private:
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f; // filter coefficients
    float x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f; // filter memory
};
