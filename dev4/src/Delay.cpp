#include "Delay.h"
#include <algorithm> // for std::clamp, std::min

// Initializes the circular buffer for delay processing
Delay::Delay(int sampleRate, float maxDelaySeconds)
    : sampleRate(sampleRate), writeIndex(0) {
    maxSamples = static_cast<int>(maxDelaySeconds * sampleRate);
    buffer.resize(maxSamples, 0.0f);
}

// Sets the delay time (in seconds) and mix level (0 = dry, 1 = fully wet)
void Delay::setParameters(float delayTimeSeconds, float mixAmount) {
    std::lock_guard<std::mutex> lock(delayMutex);
    delayTime = std::clamp(delayTimeSeconds, 0.1f, 2.0f);
    mix = std::clamp(mixAmount, 0.0f, 1.0f);
}

// Processes one audio sample through the delay effect
float Delay::process(float inputSample) {
    std::lock_guard<std::mutex> lock(delayMutex);

    int delaySamples = static_cast<int>(delayTime * sampleRate);
    delaySamples = std::min(delaySamples, maxSamples - 1);

    int readIndex = (writeIndex - delaySamples + maxSamples) % maxSamples;
    float delayed = buffer[readIndex];

    float feedbackDecay = 0.5f; // Feedback gain to simulate echo tail
    buffer[writeIndex] = inputSample + delayed * feedbackDecay;

    writeIndex = (writeIndex + 1) % maxSamples;

    return inputSample + delayed * mix;
}
