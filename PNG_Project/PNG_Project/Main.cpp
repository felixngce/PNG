//Set to be the entry point of the engine for now
#include "Engine.h"

#include <iostream>

using namespace png;

int main() {
    engine coreEngine{};

    if (!coreEngine.init()) {
        //Debug for fail init
        std::cout << "init fail" << std::endl;
    }
 
    /* Loop until the user closes the window */
    while (coreEngine.engineRunning())
    {
        coreEngine.run();
    }

    coreEngine.unload();

    return 0;
}