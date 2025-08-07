

#include "Filter.h"
#include "common/AudioConstants.h"
#include <cmath>
#include <algorithm>

Filter::Filter()
:  cutoff(1000.0f), resonance(0.5f),
  a0(1.0f), a1(0.0f), a2(0.0f), b1(0.0f), b2(0.0f),
  x1(0.0f), x2(0.0f), y1(0.0f), y2(0.0f) {
    updateCoefficients();       //Sets coefficients to their initial values
}

void Filter::setCutoff(float newCutoff) {
    cutoff = std::clamp(newCutoff, AudioConstants::FILTER_CUTOFF_MIN, AudioConstants::FILTER_CUTOFF_MAX);
    updateCoefficients();
}

void Filter::setResonance(float newResonance) {
    resonance = std::clamp(newResonance, 0.01f, 0.99f); //Avoid 0-1 for stability
    updateCoefficients();
}

void Filter::updateCoefficients() {
    cutoff = std::clamp(cutoff, 20.0f, AudioConstants::FILTER_CUTOFF_MAX - 50.0f);
    resonance = std::clamp(resonance, 0.01f, 0.99f);
    float q = 0.5f / (1.0f - resonance);
    float omega = 2.0f * AudioConstants::PI * cutoff / AudioConstants::SAMPLE_RATE;
    float alpha = std::sin(omega) / (2.0f * q);
    float cosw = std::cos(omega);
    float norm = 1.0f / (1.0f + alpha);
    a0 = (1.0f - cosw) * 0.5f * norm;
    a1 = (1.0f - cosw) * norm;
    a2 = (1.0f - cosw) * 0.5f * norm;
    b1 = -2.0f * cosw * norm;
    b2 = (1.0f - alpha) * norm;
}
void Filter::setAutoVariation(float freq, float amount) {
    autoVarFreq = freq;
    autoVarAmount = amount;
}


void Filter::process(float* buffer) {
    float timeStep = 1.0f / AudioConstants::SAMPLE_RATE;

    for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i) {
        //  Générer la valeur de cutoff modulée
        float modulatedCutoff = cutoff + sinf(2.0f * AudioConstants::PI * autoVarFreq * time) * autoVarAmount * 5000.0f;

        //  Clamper pour éviter les valeurs absurdes
        modulatedCutoff = std::clamp(modulatedCutoff, AudioConstants::FILTER_CUTOFF_MIN, AudioConstants::FILTER_CUTOFF_MAX - 50.0f);

        //  Calcul direct des coefficients
        float q = 0.5f / (1.0f - resonance);
        float omega = 2.0f * AudioConstants::PI * modulatedCutoff / AudioConstants::SAMPLE_RATE;
        float alpha = sinf(omega) / (2.0f * q);
        float cosw = cosf(omega);
        float norm = 1.0f / (1.0f + alpha);

        float localA0 = (1.0f - cosw) * 0.5f * norm;
        float localA1 = (1.0f - cosw) * norm;
        float localA2 = (1.0f - cosw) * 0.5f * norm;
        float localB1 = -2.0f * cosw * norm;
        float localB2 = (1.0f - alpha) * norm;

        //  Application du filtre avec coefficients temporaires
        float x = buffer[i];
        float y = localA0 * x + localA1 * x1 + localA2 * x2 - localB1 * y1 - localB2 * y2;
        buffer[i] = y;

        x2 = x1;
        x1 = x;
        y2 = y1;
        y1 = y;

        // ➤ 5. Incrément temps
        time += timeStep;
    }
}



