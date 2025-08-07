
#ifndef FILTER_H
#define FILTER_H

#pragma once

class Filter {
public:
    Filter();
    void setCutoff(float cutoff);
    void setResonance(float resonance);
    void process(float* buffer);
    void setAutoVariation(float freq, float amount);

private:
    void updateCoefficients();
    float cutoff;
    float resonance;
    float a0, a1, a2, b1, b2;           //Filter Coef
    float x1, x2, y1, y2;               //in/out memorize
    float time = 0.0f; // en secondes
    float autoVarFreq = 0.0f;
    float autoVarAmount = 0.0f;

};

#endif // FILTER_H
