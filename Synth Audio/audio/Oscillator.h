//
// Created by letur on 20-04-25.
//

#ifndef OSCILLATOR_H
#define OSCILLATOR_H

#include <cstdlib> // pour rand()
#include <ctime>

#pragma once


// Enum for available wawveforms
enum class Waveform {
    SINE = 0,
    SQUARE,
    SAW,
    TRIANGLE,
    NOISE
};

class Oscillator {
public:
    Oscillator();
    void setFrequency(float freq);
    void setWaveform(Waveform wf);
    void resetPhase();
    void noteOn(float * buffer);
    void applyMiniFadeOut(float* buffer, int fadeSamples);
    void process(float* buffer);  // Generate signal in buffer

private:
    // adoucissement
    bool adoucissement = false;
    float picValue = 0.95f;
    int samplesAdoucissement = 20;
    int iAdouci = 0;
    bool isTransition = false;
    float applyAdoucissement(float value);

    float frequency;
    float phase;
    Waveform waveform;
    float nextSample();
    float (Oscillator::*waveformFunction)() = &Oscillator::sineWave; // Function pointer
    float sineWave();
    float squareWave();
    float sawWave();
    float triangleWave();
    float noiseWave();
};

#endif //OSCILLATOR_H
