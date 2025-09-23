
# C++ Audio Synthesizer

This project is a real-time audio synthesizer developed in C++ as part of the 4DEV4D course (HE2B - ESI).  
It demonstrates digital sound synthesis concepts such as oscillators, envelopes, filters, and audio effects, combined with a graphical user interface for live sound control.

## Features

- Multiple oscillators: sine, square, sawtooth
- ADSR envelope generator (Attack, Decay, Sustain, Release)
- Low-pass filter with adjustable cutoff and resonance
- Delay effect with circular buffer
- Real-time audio generation with PortAudio
- Graphical user interface built with SDL3 and Dear ImGui
- Thread-safe architecture ensuring smooth interaction between UI and audio engine

## Technologies

- C++17  
- [SDL3](https://github.com/libsdl-org/SDL) (graphics and window management)  
- [Dear ImGui](https://github.com/ocornut/imgui) (user interface)  
- [PortAudio](http://www.portaudio.com/) (audio streaming)  
- CMake (build system)  

## Project Structure

```

cpp-audio-synthesizer/
│── include/           # Header files (Oscillator, Envelope, Filter, Delay, etc.)
│── src/               # Implementation files
│   ├── main.cpp       # Entry point with UI loop
│   ├── AudioGenerator.cpp
│   ├── Oscillator.cpp
│   ├── Envelope.cpp
│   ├── Filter.cpp
│   └── Delay.cpp
│── CMakeLists.txt     # Build configuration
└── README.md

```

## Installation and Execution

### 1. Prerequisites
- A C++17 compatible compiler (GCC, Clang, or MSVC)
- [CMake](https://cmake.org/) (version 3.15+ recommended)
- Development libraries for:
  - SDL3
  - Dear ImGui
  - PortAudio

### 2. Clone the repository
```bash
git clone https://github.com/<your-username>/cpp-audio-synthesizer.git
cd cpp-audio-synthesizer
````

### 3. Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 4. Run

```bash
./cpp-audio-synthesizer
```

## Usage

* Use the graphical interface to select oscillator type and frequency.
* Adjust ADSR envelope parameters to shape the sound.
* Tune the low-pass filter cutoff and resonance to sculpt timbre.
* Enable the delay effect and configure feedback/mix for echoes.
* Play notes through the UI and hear changes applied in real time.

## Development Notes

* The project follows a modular architecture with separate classes for oscillators, envelopes, filters, and effects.
* Thread-safety is ensured with mutexes to synchronize access between the audio rendering thread and the UI thread.
* The synthesizer demonstrates subtractive synthesis principles and can serve as a foundation for more advanced audio projects.

## Author

Developed by Hodo Souleiman Ahmed as part of the 4DEV4D course (HE2B - ESI).

```

Veux-tu que je génère aussi un petit **`CMakeLists.txt` exemple prêt à l’emploi** pour accompagner ce README, afin que ton dépôt soit compilable directement ?
```
