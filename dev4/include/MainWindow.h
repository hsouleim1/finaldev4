#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <SDL3/SDL.h>
#include <chrono>

class MainWindow {
public:
    void init(); // Initialize SDL window and renderer
    void run();  // Main event/render loop

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    std::chrono::steady_clock::time_point noteStart; // Note start time
    bool noteActive = false;                         // Is a note currently active?
};

#endif
