#ifndef ENVELOPE_H
#define ENVELOPE_H

class Envelope {
public:
    void setAttackRelease(float atk, float rel);
    float getAmplitude(bool keyDown);

private:
    float attack = 0.1f;   // Time to reach full amplitude
    float release = 0.5f;  // Time to decay after key release
    float amplitude = 0.0f; // Current amplitude level
};

#endif
