//Set to be the entry point of the engine for now
#include "Engine.h"
#include "Debug.h"

#include <iostream>
#include <exception>

#include "Matrix3x3.h"
#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include "Window.h"
#include "Render.h"
#include "Shader.h"

#include <crtdbg.h> // Required for _CrtSetDbgFlag and related functions


using namespace png;

int main() {

#if defined(DEBUG) | defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

    //_CrtSetBreakAlloc(2067);


    try {
        FPSControlType& fpsControl = FPSControlType::getInstance();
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
            //Start time of game loop, Ensure always at the top
            fpsControl.start();

            coreEngine.run();

            //End Time of Game loop. Always at the bottom
            fpsControl.end();
        }

        coreEngine.unload();
        return 0;
    }
    catch(...) {
       pngDebug::catching(); 
    }

    return 0;
    
}