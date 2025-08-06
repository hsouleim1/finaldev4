#ifndef SIMPLE_SYNTH_AUDIOGENERATOR_H
#define SIMPLE_SYNTH_AUDIOGENERATOR_H

#include "common/AudioParams.h"
#include "portaudio.h"

class AudioGenerator {
public:
    AudioGenerator(LockedPOD& sharedParams);
    void init();
    void SetCurrentTime();

private:
    static int audioCallback( const void *inputBuffer, void *outputBuffer,
                              unsigned long framesPerBuffer,
                              const PaStreamCallbackTimeInfo* timeInfo,
                              PaStreamCallbackFlags statusFlags,
                              void * );
    PaStream *stream {nullptr};
    LockedPOD& params;
    double currentTimeInSeconds {0.0};
};


#endif //SIMPLE_SYNTH_AUDIOGENERATOR_H
