
#ifndef TESTINSTRUCT_MAINWINDOW_H
#define TESTINSTRUCT_MAINWINDOW_H

#include <SDL3/SDL.h>
#include "common/AudioParams.h"

class MainWindow {
public :
    MainWindow(LockedPOD& params);
    void init();
    void run();
private:
    void draw();
    SDL_Window* window { nullptr };
    SDL_Renderer* renderer { nullptr };
    LockedPOD& params;
};

#endif //TESTINSTRUCT_MAINWINDOW_H
