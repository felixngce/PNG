//Set to be the entry point of the engine for now
#include "Engine.h"

#include <iostream>

using namespace png;

int main() {
    FPSControlType& fpsControl = FPSControlType::getInstance();
    engineType coreEngine{};
        

    if (!coreEngine.init()) {
        //Debug for fail init
        std::cout << "init fail" << std::endl;
    }

    /* Loop until the user closes the window */
    while (coreEngine.engineRunning())
    {
        //Start time of game loop, Ensure always at the top
        fpsControl.start();

        coreEngine.run();

        //End Time of Game loop. Always at the bottom
        fpsControl.end();
    }

    coreEngine.unload();

    return 0;
}