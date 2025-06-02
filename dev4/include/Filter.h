#ifndef FILTER_H
#define FILTER_H

class Filter {
public:
    void setCutoff(float cutoff);
    void setResonance(float resonance);
    float process(float input); // Apply low-pass filter to input

private:
    float cutoff = 1000.0f;     // Cutoff frequency
    float resonance = 0.5f;     // Resonance amount

    float buf0 = 0.0f;          // Filter buffer 1
    float buf1 = 0.0f;          // Filter buffer 2

    float feedback = 0.0f;      // Feedback factor for resonance
};

#endif
