//
// Created by letur on 15-04-25.
//

#include "AudioParams.h"

#include <iostream>
#include <mutex>
using Lock = std::lock_guard<std::mutex>;

struct LockedPOD;

struct POD {
  //OSC1
  bool oscillator1Enabled=true;
  int oscillator1WaveForm=0;
  float oscillator1Phase=0.0f;
  float oscillator1FrequencyOffset = 0.0f;
  //OSC2
  bool oscillator2Enabled=true;
  int oscillator2WaveForm=2;
  float oscillator2Phase=0.0f;
  //ADSR
  float attack=0.5f;
  float sustainLevel=1.0f;
  float release=0.5f;
  //FILTERS
  bool filterEnabled = true;
  float filterCutOff=22050.0f;
  float filterResonance=0.5f;
  bool delayEnabled = true;
  float delayTime=0.2f;
  float delayMix=0.2f;
  //TRIGGERS
  bool notePressed = false;
  int noteIndex = 0;

  POD& operator=(const LockedPOD & others);
};

// Version thread-safe de POD
struct LockedPOD {
  mutable std::mutex mtx;
  POD data;

  // Copy from POD to LockedPOD
  void operator=(const POD& other) {
    std::lock_guard<std::mutex> lock(mtx);
    data = other;
  }

  // Copy from LockedPOD to POD
  POD getCopy() const {
    std::lock_guard<std::mutex> lock(mtx);
    return data;
  }
};

// = sign implementation
inline POD& POD::operator=(const LockedPOD& other) {
  std::lock_guard<std::mutex> lock(other.mtx);
  *this = other.data;
  return *this;
}