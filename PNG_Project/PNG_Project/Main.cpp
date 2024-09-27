//Set to be the entry point of the engine for now
#include "Engine.h"
#include "Debug.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <exception>


#include "Matrix3x3.h"
#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
//#include "ImGui/backends/imgui_impl_opengl2.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include "Window.h"
#include "Render.h"
#include "Shader.h"

using namespace png;

int main() {
    try{

        engineType coreEngine{};
        // Set error callback (optional but useful for debugging)

        //IMGUI IMPLEMENTATION. COMMENT OUT WINDOW IMPLEMENTATION IF USING////////////////////////////////////
        if (!coreEngine.init()) {
            //Debug for fail init
            std::cout << "init fail" << std::endl;
        }

        /* Loop until the user closes the window */
        while (coreEngine.engineRunning())
        {
            //Start time of game loop, Ensure always at the top
            double startTime = glfwGetTime();


            coreEngine.run();
            //End Time of Game loop. Always at the bottom
            double endTime = glfwGetTime();
            double elapsedTime = endTime - startTime;
            if (elapsedTime < coreEngine.targetFrameTime) {
                double sleepTime = coreEngine.targetFrameTime - elapsedTime;
                std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
            }
            
        }
        if (!coreEngine.init()) {
            //Debug for fail init
            std::cout << "init fail" << std::endl;
        }
    
            // /* Loop until the user closes the window */
            // while (coreEngine.engineRunning())
            // {
            //     
            //     coreEngine.run();
                

            //     /
            // }

        coreEngine.unload();


        glfwTerminate();
        return 0;

    }
    catch(...) {
       pngDebug::catching(); 
    }
    
 //   return 0;
}