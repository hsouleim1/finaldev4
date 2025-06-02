#ifndef AUDIOGENERATOR_H
#define AUDIOGENERATOR_H

#include <portaudio.h>
#include <mutex>
#include "Oscillator.h"
#include "Envelope.h"
#include "WaveType.h"
#include "Filter.h"
#include "Delay.h"
#include "Constants.h"

// Singleton class to generate audio samples using oscillators, envelope, filter and delay
class AudioGenerator {
public:
    static AudioGenerator& getInstance();

    float generateSample(); // no need to pass time 't' anymore

    // Oscillator controls
    void setOsc1(bool active, WaveType type, float offset);
    void setOsc2(bool active, float offset);

    // Envelope attack/release control
    void setEnvelope(float attack, float release);

    // Filter controls
    void setCutoff(float freq);
    void setResonance(float r);
    void setFilter(float cutoff, float resonance);

    // Note selection
    void setNote(int index);

    // Delay effect parameters
    void setDelay(float time, float mix);
    void setDelayTime(float seconds); // Set delay time in seconds
    void setDelayMix(float mix);      // Set dry/wet mix (0.0 to 1.0)

    // Start PortAudio stream
    bool init();

    // Key state management
    void setKeyPressed(bool pressed);
    bool isKeyPressed();

private:
    AudioGenerator() = default;
    ~AudioGenerator();

    // Internal processing objects
    Filter filter;
    Delay delay = Delay(SAMPLE_RATE);
    Oscillator osc1, osc2;
    Envelope envelope;

    // Oscillator parameters
    bool osc1Active = true, osc2Active = false;
    float offset1 = 0.0f, offset2 = 0.0f;

    // Filter parameters
    float cutoff = 1000.f;
    float resonance = 0.5f;

    // Delay parameters
    float delayTime = 0.5f;  // in seconds
    float delayMix = 0.5f;   // between 0 and 1

    // Note and keyboard control
    int noteIndex = -1;
    bool keyPressed = false;

    // PortAudio callback
    static int paCallback(const void*, void*, unsigned long,
                          const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags, void* userData);
    PaStream* stream = nullptr;

    // Mutex to safely update shared parameters across threads
    std::mutex paramMutex;
};

#endif
