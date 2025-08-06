//
// Created by letur on 20-04-25.
//

#ifndef ENVELOPE_H
#define ENVELOPE_H

enum class EnvelopeStage {
    IDLE,
    ATTACK,
    DECAY,
    SUSTAIN,
    RELEASE
};

class Envelope {
public:
    Envelope();
    void setParameters(float a, float d, float s, float r); //ADSR
    void noteOn();  // Called when a touch is pressed
    void noteOff(); // Called when a touch is released
    void process(float* buffer);
    bool isActive() const;

private:
    EnvelopeStage stage;
    float level;
    float attackTime, decayTime, sustainLevel, releaseTime;
    int currentSample;
    int samplesInStage;
    float startLevel;
    void enterStage(EnvelopeStage newStage);
};


#endif //ENVELOPE_H
