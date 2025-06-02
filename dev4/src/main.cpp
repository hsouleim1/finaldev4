#include "MainWindow.h"
#include "AudioGenerator.h"
#include <../libraries/portaudio/include/portaudio.h>
#include <iostream>
#include "Constants.h"

// PortAudio callback: generates and writes audio samples to the output buffer
static int audioCallback(const void*, void* outputBuffer,
                         unsigned long framesPerBuffer,
                         const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags,
                         void*) {
    float* out = static_cast<float*>(outputBuffer);
    static float time = 0.0f;
    const float dt = 1.0f / SAMPLE_RATE;

    for (unsigned long i = 0; i < framesPerBuffer; ++i) {
        float sample = AudioGenerator::getInstance().generateSample();
        time += dt;
        out[2 * i]     = sample; // Left channel
        out[2 * i + 1] = sample; // Right channel
    }

    return paContinue;
}

int main() {
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::cerr << "PortAudio error: " << Pa_GetErrorText(err) << std::endl;
        return 1;
    }

    PaStream* stream;

    // Open default audio output stream (stereo, 44100 Hz, float samples)
    err = Pa_OpenDefaultStream(&stream,
                               0, 2,
                               paFloat32,
                               SAMPLE_RATE,
                               256,
                               audioCallback,
                               nullptr);

    if (err != paNoError) {
        std::cerr << "Stream opening error: " << Pa_GetErrorText(err) << std::endl;
        return 1;
    }

    Pa_StartStream(stream);

    // Launch main application window
    MainWindow mainWindow;
    mainWindow.init();
    mainWindow.run();

    // Clean up PortAudio resources
    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 0;
}
