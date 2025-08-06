#include "Envelope.h"
#include "common/AudioConstants.h"
#include <algorithm>

Envelope::Envelope()
    : stage(EnvelopeStage::IDLE), level(0.0f),
      attackTime(0.01f), decayTime(0.1f), sustainLevel(0.8f), releaseTime(0.2f),
      currentSample(0), samplesInStage(0), startLevel(0.0f) {}

void Envelope::setParameters(float a, float d, float s, float r) {
    attackTime = std::clamp(a, 0.02f, 1.0f);
    decayTime = std::clamp(d, 0.01f, 1.0f);
    sustainLevel = std::clamp(s, 0.01f, 1.0f);
    releaseTime = std::clamp(r, 0.02f, 2.0f);
}

void Envelope::noteOn() {
    enterStage(EnvelopeStage::ATTACK);
}

void Envelope::noteOff() {
    enterStage(EnvelopeStage::RELEASE);
}

void Envelope::enterStage(EnvelopeStage newStage) {
    stage = newStage;
    currentSample = 0;
    switch (stage) {
        case EnvelopeStage::ATTACK:
            samplesInStage = static_cast<int>(attackTime * AudioConstants::SAMPLE_RATE);
            startLevel = level; // <- NEW: Starts from the actual value
            break;
        case EnvelopeStage::DECAY:
            samplesInStage = static_cast<int>(decayTime * AudioConstants::SAMPLE_RATE);
            break;
        case EnvelopeStage::RELEASE:
            samplesInStage = static_cast<int>(releaseTime * AudioConstants::SAMPLE_RATE);
            startLevel = level;
            break;
        default:
            samplesInStage = 0;
    }
}

void Envelope::process(float* buffer) {
    for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i) {
        switch (stage) {
            case EnvelopeStage::IDLE:
                level = 0.0f;
                break;
            case EnvelopeStage::ATTACK:
                level = startLevel + (1.0f - startLevel) * static_cast<float>(currentSample) / samplesInStage;
                if (++currentSample >= samplesInStage)
                    enterStage(EnvelopeStage::DECAY);
                break;
            case EnvelopeStage::DECAY:
                level = 1.0f - (1.0f - sustainLevel) *
                        static_cast<float>(currentSample) / samplesInStage;
                if (++currentSample >= samplesInStage)
                    enterStage(EnvelopeStage::SUSTAIN);
                break;
            case EnvelopeStage::SUSTAIN:
                level = sustainLevel;
                break;
            case EnvelopeStage::RELEASE:
                level = startLevel * (1.0f - static_cast<float>(currentSample) / samplesInStage);
                if (++currentSample >= samplesInStage)
                    enterStage(EnvelopeStage::IDLE);
                break;
        }
        buffer[i] *= level;
    }
}
