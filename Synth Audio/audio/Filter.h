//
// Created by letur on 26-04-25.
//

#ifndef FILTER_H
#define FILTER_H

#pragma once

class Filter {
public:
    Filter();
    void setCutoff(float cutoff);
    void setResonance(float resonance);
    void process(float* buffer);
private:
    void updateCoefficients();
    float cutoff;
    float resonance;
    float a0, a1, a2, b1, b2;           //Filter Coef
    float x1, x2, y1, y2;               //in/out memorize
};

#endif // FILTER_H
