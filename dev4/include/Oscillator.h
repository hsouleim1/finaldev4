#ifndef OSCILLATOR_H
#define OSCILLATOR_H

#include "WaveType.h"
#include "Constants.h"

class Oscillator {
public:
    void setType(WaveType type);     // Set waveform type (sine, square, etc.)
    void setFrequency(float f);      // Set oscillator frequency
    float generate();                // Generate one sample

private:
    float frequency = 440.0f;        // Current frequency in Hz
    float phase = 0.0f;              // Phase accumulator
    WaveType waveType = WaveType::SINE; // Current waveform type
};

#endif
