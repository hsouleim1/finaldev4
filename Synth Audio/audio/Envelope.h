#ifndef ENVELOPE_H
#define ENVELOPE_H

enum class EnvelopeStage {
    IDLE,
    ATTACK,
    HOLD,
    RELEASE
};

class Envelope {
public:
    Envelope();
    void setParameters(float a, float r); // AR
    void noteOn();   // Called when key pressed
    void noteOff();  // Called when key released
    void process(float* buffer); // Apply envelope to audio buffer
    bool isActive() const;

private:
    EnvelopeStage stage;
    float level;
    float attackTime, releaseTime;
    int currentSample;
    int samplesInStage;
    float startLevel;

    void enterStage(EnvelopeStage newStage);
};

#endif // ENVELOPE_H
