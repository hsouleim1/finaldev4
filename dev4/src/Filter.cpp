#include "Filter.h"
#include "Constants.h"
#include <cmath>
#include <algorithm>

// Clamp the cutoff frequency to a safe range
void Filter::setCutoff(float newCutoff) {
    cutoff = std::clamp(newCutoff, 20.0f, 8000.0f);
}

// Clamp the resonance to avoid instability
void Filter::setResonance(float newResonance) {
    resonance = std::clamp(newResonance, 0.0f, 0.9f);
}

// Apply a 2-stage low-pass filter (Moog-style)
float Filter::process(float input) {
    float f = 2.0f * sinf(PI * cutoff / SAMPLE_RATE);
    f = std::min(f, 0.99f); // avoid excessive feedback

    feedback = resonance + resonance / (1.0f - f + 1e-5f);

    buf0 += f * (input - buf0 + feedback * (buf0 - buf1));
    buf1 += f * (buf0 - buf1);

    return buf1;
}
