#include "interface/MainWindow.h"
#include "audio/AudioGenerator.h"
#include "common/AudioParams.h"



int main() {
    LockedPOD sharedParams;
    AudioGenerator audio_generator(sharedParams);
    audio_generator.init();
    MainWindow mainWindow(sharedParams);
    mainWindow.init();
    mainWindow.run();
    return 0;
}
