#include "Oscillator.h"
#include <cmath>            // For std::sin, std::floor
#include "constants.h"      // For SAMPLE_RATE and PI

// Sets the waveform type (sine, square, saw)
void Oscillator::setType(WaveType type) {
    waveType = type;
}

// Sets the oscillator frequency in Hz
void Oscillator::setFrequency(float f) {
    frequency = f;
}

// Generates one audio sample based on the selected waveform
float Oscillator::generate() {
    float value = 0.0f;

    switch (waveType) {
    case WaveType::SINE:
        value = std::sin(phase);
        break;

    case WaveType::SQUARE:
        value = std::sin(phase) > 0 ? 1.0f : -1.0f;
        break;

    case WaveType::SAW:
        value = 2.0f * (phase / (2.0f * PI) - std::floor(phase / (2.0f * PI) + 0.5f));
        break;
    }

    // Advance phase
    phase += 2.0f * PI * frequency / SAMPLE_RATE;

    // Wrap phase to keep it within [0, 2π]
    if (phase >= 2.0f * PI)
        phase -= 2.0f * PI;

    // Output scaled to prevent clipping
    return value * 0.5f;
}
