//
// Created by letur on 28-04-25.
//

#ifndef AUDIO_CONSTANTS_H
#define AUDIO_CONSTANTS_H
#include <numbers>

namespace AudioConstants {
    constexpr float PI = std::numbers::pi_v<float> ;
    constexpr float TWO_PI = PI * 2.0f;
    constexpr float SAMPLE_RATE = 44100.0f;
    constexpr int FRAMES_PER_BUFFER = 256;
    constexpr int DELAY_BUFFER = static_cast<int>(SAMPLE_RATE); //ASSUMING ALWAYS MAX 1 SECOND
    constexpr float FILTER_CUTOFF_MIN = 100.0f;
    constexpr float FILTER_CUTOFF_MAX =0.5*SAMPLE_RATE;
}

#endif // AUDIO_CONSTANTS_H

