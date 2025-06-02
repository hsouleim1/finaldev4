#ifndef DELAY_H
#define DELAY_H

#include <vector>
#include <mutex>

class Delay {
public:
    Delay(int sampleRate, float maxDelaySeconds = 2.0f);
    float process(float inputSample); // Apply delay to a sample
    void setParameters(float delayTime, float mix); // Set delay time and mix

private:
    std::vector<float> buffer;
    int writeIndex;
    int sampleRate;
    int maxSamples;

    float delayTime = 0.5f; // Delay duration in seconds
    float mix = 0.5f;       // Wet/dry mix

    std::mutex delayMutex; // For thread-safe access
};

#endif // DELAY_H
