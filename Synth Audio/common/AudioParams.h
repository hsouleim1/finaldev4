#ifndef AUDIO_PARAMS_H
#define AUDIO_PARAMS_H

#include <mutex>
#include "AudioConstants.h"

// AudioParameters = Plain Old Data : contient tous les paramètres simples
struct AudioParameters {
    // OSC1
    bool oscillator1Enabled = true;
    int oscillator1WaveForm = 0;
    float oscillator1Phase = 0.0f;
    float oscillator1FrequencyOffset = 0.0f;
    float oscillator1Volume = 0.5f;

    // OSC2
    bool oscillator2Enabled = true;
    int oscillator2WaveForm = 1;
    float oscillator2Phase = 0.0f;
    float oscillator2FrequencyOffset = 0.0f;
    float oscillator2Volume = 0.5f;

    // OSC3
    bool oscillator3Enabled = true;
    int oscillator3WaveForm = 2; // Triangle par défaut
    float oscillator3Phase = 0.0f;
    float oscillator3FrequencyOffset = 0.0f;
    float oscillator3Volume = 0.5f;
    // AR
    float attack = 0.5f;
    float release = 0.5f;

    // FILTRE
    bool filterEnabled = true;
    float filterCutOff = 0.5f * AudioConstants::SAMPLE_RATE;
    float filterResonance = 0.5f;

    // DELAY
    bool delayEnabled = true;
    float delayTime = 0.2f;
    float delayMix = 0.2f;

    // TRIGGERS
    bool notePressed = false;
    int noteIndex = 0;

    //OCTAVE
    int octave = 0;

    //VARIATION AUTO FILTRE
    float filterAutoVariationFrequency = 5.0f; // Hz, entre 1 et 20
    float filterAutoVariationAmount = 0.0f;    // entre 0.0 et 1.0


    // VOLUME MASTER
    float volume = 1.0f;
};

// Version thread-safe
class LockedPOD {
public:
    LockedPOD() = default;

    AudioParameters getCopy() const {
        std::lock_guard<std::mutex> lock(mtx);
        return data;
    }

    void setCopy(const AudioParameters& newData) {
        std::lock_guard<std::mutex> lock(mtx);
        data = newData;
    }

private:
    mutable std::mutex mtx;
    AudioParameters data;
};

#endif // AUDIO_PARAMS_H
