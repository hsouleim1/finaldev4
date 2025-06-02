#include "Envelope.h"
#include <algorithm>
#include "Constants.h"

// Sets attack and release times
void Envelope::setAttackRelease(float a, float r) {
    attack = a;
    release = r;
}

// Computes current amplitude based on key state
float Envelope::getAmplitude(bool keyDown) {
    float dt = 1.0f / SAMPLE_RATE;

    if (keyDown) {
        // Attack phase: ramp up to 1.0
        amplitude += dt / std::max(attack, 0.001f);
        amplitude = std::min(amplitude, 1.0f);
    } else {
        // Release phase: ramp down to 0.0
        amplitude -= dt / std::max(release, 0.001f);
        amplitude = std::max(amplitude, 0.0f);
    }

    return amplitude;
}
