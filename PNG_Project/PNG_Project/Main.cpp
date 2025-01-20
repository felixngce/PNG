/*!************************************************************************
\file   Main.cpp
\author Yuen Harriman, 2301447, Harriman.yuen@digipen.edu
\co-author Yu XiaoTing, 2301512, xiaoting.yu@digipen.edu
           Sherrayne Chloe Tay, 2301525, tay.h@digipen.edu
           Gabriel Peh, 2301454, peh.j@digipen.edu
           Felix Ng Chin Ee, 2301432, f.ng@digipen.edu
           Soo En Serene, 2301500, s.enserene@digipen.edu

\date 27 Sept 2024

\brief
    This is the entry point of the game engine, responsible for initializing
    and running the core engine loop. It sets up the necessary components,
    controls the game loop with FPS control, and handles cleanup when the
    engine stops running. The engine is initialized through the
    `engineType` class, and its main operations occur in the `run()`
    function, while timing and control are handled by `FPSControlType`.

\The functions consist of:
    - main(): The entry point of the program. Initializes the core engine,
      manages the game loop, and handles any exceptions that may occur.
************************************************************************/
//Set to be the entry point of the engine for now
#include "Engine.h"
#include "Debug.h"
#include "CurrentContext.h"

#include <iostream>
#include <exception>

#include "Matrix3x3.h"
#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include "Window.h"

#include <crtdbg.h> // Required for _CrtSetDbgFlag and related functions


using namespace png;

int WinMain() {

#if defined(DEBUG) | defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    //_CrtSetBreakAlloc(6390);
#endif


    try {
        
        engineType coreEngine{};
        // Set error callback (optional but useful for debugging)

        if (!coreEngine.init()) {
            //Debug for fail init
            //std::cout << "init fail" << std::endl;
            throw("Core Engine: init fail");
        }
        /* Loop until the user closes the window */
        while (coreEngine.engineRunning())
        {
            double temp = currentContextType::getInstance().getFPSControl().fixedDT;
            //Start time of game loop, Ensure always at the top
            currentContextType::getInstance().getFPSControl().start();

            coreEngine.run();

            //End Time of Game loop. Always at the bottom
            currentContextType::getInstance().getFPSControl().end();
        }

        coreEngine.unload();
        return 0;
    }
    catch(...) {
       pngDebug::catching(); 
    }
    return 0;
    
}