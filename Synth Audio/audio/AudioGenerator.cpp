#include <iostream>
#include "AudioGenerator.h"
#include "common/AudioParams.h"
#include "Oscillator.h"
#include "Envelope.h"
#include "Filter.h"
#include "common/AudioConstants.h"
#include <cmath>





AudioGenerator::AudioGenerator(LockedPOD& sharedParams) : params(sharedParams) {}

void AudioGenerator::init() {
    PaError errorInit = Pa_Initialize();
    if (errorInit != paNoError) {
        std::cerr << "PortAudio error 1 in Pa_Initialize(): "
                  << Pa_GetErrorText(errorInit) << std::endl;
        return;
    }

    PaError errorStream = Pa_OpenDefaultStream(&stream,
                                               0, 2, paFloat32,
                                               AudioConstants::SAMPLE_RATE,
                                               AudioConstants::FRAMES_PER_BUFFER,
                                               audioCallback,
                                               this);
    if (errorStream != paNoError) {
        std::cerr << "PortAudio error in Pa_OpenDefaultStream(): "
                  << Pa_GetErrorText(errorStream) << std::endl;
        return;
    }

    errorStream = Pa_StartStream(stream);
    if (errorStream != paNoError) {
        std::cerr << "PortAudio error 2 in Pa_StartStream(): "
                  << Pa_GetErrorText(errorStream) << std::endl;
    }
}

int AudioGenerator::audioCallback(const void* inputBuffer,

                                  void* outputBuffer,
                                  unsigned long framesPerBuffer,
                                  const PaStreamCallbackTimeInfo* timeInfo,
                                  PaStreamCallbackFlags statusFlags,
                                  void* userData) {
    auto* generatorPtr = static_cast<AudioGenerator*>(userData);
    LockedPOD& params = generatorPtr->params;
    AudioParameters paramsSnapshot = params.getCopy();

    float* audioBuffer = reinterpret_cast<float*>(outputBuffer);


    //The initialisation

    // CREATE STATIC OBJECTS
    static Oscillator osc1;
    static Oscillator osc2;
    static Oscillator osc3;
    static int nbOsc;
    static Envelope envelope;
    static Filter filter;

    // VARIABLES
    float buffer1[AudioConstants::FRAMES_PER_BUFFER];
    float buffer2[AudioConstants::FRAMES_PER_BUFFER];
    float buffer3[AudioConstants::FRAMES_PER_BUFFER];
    float mixBuffer[AudioConstants::FRAMES_PER_BUFFER];
    static bool wasPressedLastFrame = false;
    static bool wasOsc1Enabled = true;
    static bool wasOsc2Enabled = true;

    //The parameters application

    //TRIGGERS
    // Transition detection
    bool isPressedNow = paramsSnapshot.notePressed;
    if (isPressedNow && !wasPressedLastFrame) {
        envelope.noteOn();
    }
    else if (!isPressedNow && wasPressedLastFrame) {
        osc1.applyMiniFadeOut(mixBuffer, 32);  // 32 échantillons ≈ 0.7ms à 44100 Hz
        osc2.applyMiniFadeOut(mixBuffer, 32);
        envelope.noteOff();
    }
    //trigger state save
    wasPressedLastFrame = isPressedNow;

    //NOTE PLAYED
    //Sets the note frequency
    float baseFrequency = 261.626f; // C4
    float noteFreq = baseFrequency * std::pow(2.0f, paramsSnapshot.noteIndex / 12.0f);
    osc1.setFrequency(noteFreq);

    //OSCILLATORS
    //Sets OSC1 waveform
    osc1.setWaveform(static_cast<Waveform>(paramsSnapshot.oscillator1WaveForm));
    osc1.setFrequency(noteFreq + paramsSnapshot.oscillator1FrequencyOffset);
    //set OSC2 waveform
    osc2.setWaveform(static_cast<Waveform>(paramsSnapshot.oscillator2WaveForm));
    osc2.setFrequency(noteFreq + paramsSnapshot.oscillator2FrequencyOffset);
    //set OSC3 waveform
    osc3.setWaveform(static_cast<Waveform>(paramsSnapshot.oscillator3WaveForm));
    osc3.setFrequency(noteFreq); // Important !!



    //WAVEFORM
    //Keep the waveform in the center
    if ((paramsSnapshot.oscillator1Enabled != wasOsc1Enabled)
        ||(paramsSnapshot.oscillator2Enabled!=wasOsc2Enabled)) {
        osc1.resetPhase();
        osc2.resetPhase();
        wasOsc1Enabled=paramsSnapshot.oscillator1Enabled;
        wasOsc2Enabled=paramsSnapshot.oscillator2Enabled;
        }

    //ENVELOPE
    //Set ENVELOPE's parameters
    envelope.setParameters(
        paramsSnapshot.attack,
        paramsSnapshot.decay,
        paramsSnapshot.sustainLevel,
        paramsSnapshot.release
    );

    //FILTER
    //Set FILTER's parameters
    filter.setCutoff(paramsSnapshot.filterCutOff);
    filter.setResonance(paramsSnapshot.filterResonance);




    //The processing of the sound

    // OSCILLATORS SIGNAL MIXING
    nbOsc = 0; // Number of active oscillators

    if (paramsSnapshot.oscillator1Enabled) {
        osc1.process(buffer1);
        nbOsc++;
    } else {
        std::fill(buffer1, buffer1 + AudioConstants::FRAMES_PER_BUFFER, 0.0f);
    }

    if (paramsSnapshot.oscillator2Enabled) {
        osc2.process(buffer2);
        nbOsc++;
    } else {
        std::fill(buffer2, buffer2 + AudioConstants::FRAMES_PER_BUFFER, 0.0f);
    }

    if (paramsSnapshot.oscillator3Enabled) {
        osc3.process(buffer3);
        nbOsc++;
    } else {
        std::fill(buffer3, buffer3 + AudioConstants::FRAMES_PER_BUFFER, 0.0f);
    }

    // Calcul du volume global en évitant une division par zéro

    //mixbuffer [i]= (volumeosc1 * buffer1[i] + volumeosc2 * buffer2[i] + volumeosc3 * buffer3[i]) /(volumeosc1+volumeosc2+volumeosc3)

    if (paramsSnapshot.oscillator1Volume+paramsSnapshot.oscillator2Volume+paramsSnapshot.oscillator3Volume)
    {
        for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i)
        {
            mixBuffer[i] = (paramsSnapshot.oscillator1Volume * buffer1[i]
                +paramsSnapshot.oscillator2Volume* buffer2[i]
                +paramsSnapshot.oscillator3Volume * buffer3[i] )
            /( paramsSnapshot.oscillator1Volume+paramsSnapshot.oscillator2Volume+paramsSnapshot.oscillator3Volume);
        }
    }


    // APPLYING ENVELOPE
    envelope.process(mixBuffer);

    //APPLYING LOW PASS FILTER
    if (paramsSnapshot.filterEnabled) {
        filter.process(mixBuffer);
    }


    //APPLYING VOLUME
    for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i) {
        mixBuffer[i] = mixBuffer[i] *0.6 * paramsSnapshot.volume;
    }

    //SENDING THE STEREO SOUND
    for (int i = 0; i < AudioConstants::FRAMES_PER_BUFFER; ++i) {
        audioBuffer[2 * i] =  mixBuffer[i];     // Left
        audioBuffer[2 * i + 1] = mixBuffer[i]; // Right
    }

    //CurrentTimeInSeconds Management
    generatorPtr->currentTimeInSeconds += static_cast<double>(framesPerBuffer) / AudioConstants::SAMPLE_RATE;

    return 0;
}
