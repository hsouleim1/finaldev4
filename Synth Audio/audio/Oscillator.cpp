//
// Created by letur on 20-04-25.
//
#include "Oscillator.h"
#include "common/AudioConstants.h"
#include <cmath>
#include <cstdlib> // pour rand()
#include <ctime>

Oscillator::Oscillator()
    : frequency(0.0f), phase(0.0f), waveform(Waveform::SINE) {}

void Oscillator::setFrequency(float freq) {
    frequency = freq;
}

void Oscillator::setWaveform(Waveform wf) {
    waveform = wf;
    switch (waveform) {
        case Waveform::SINE:
            waveformFunction = &Oscillator::sineWave;
        break;
        case Waveform::SQUARE:
            waveformFunction = &Oscillator::squareWave;
        break;
        case Waveform::SAW:
            waveformFunction = &Oscillator::sawWave;
        break;
        case Waveform::TRIANGLE:
            waveformFunction = &Oscillator::triangleWave;
        break;
        case Waveform::NOISE:
            waveformFunction = &Oscillator::noiseWave;
        break;
        default:
            waveformFunction = &Oscillator::sineWave;
        break;
    }
}

void Oscillator::resetPhase() {
    phase = 0.0f;
}

void Oscillator::applyMiniFadeOut(float* buffer, int fadeSamples) {
    for (int i = 0; i < fadeSamples; ++i) {
        float fade = 1.0f - static_cast<float>(i) / fadeSamples;
        buffer[i] *= fade;
    }
}

void Oscillator::process(float* buffer) {
    float phaseStep = AudioConstants::TWO_PI * frequency / AudioConstants::SAMPLE_RATE;

    for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i) {
        buffer[i] = (this->*waveformFunction)();
        phase += phaseStep;
        if (phase >= AudioConstants::TWO_PI)
            phase -= AudioConstants::TWO_PI;
    }
}

float Oscillator::sineWave() {
    return std::sin(phase);
}

float Oscillator::squareWave() {
    return (phase < AudioConstants::PI) ? -1.0f : 1.0f;
}

float Oscillator::sawWave() {
    return 2.0f * (phase / AudioConstants::TWO_PI) - 1.0f;
}

float Oscillator::triangleWave() {
    return 2.0f * std::abs(2.0f * (phase / (2.0f * AudioConstants::PI)) - 1.0f) - 1.0f;
}
float Oscillator::noiseWave() {
    return static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f;  //appliquer un volume
}