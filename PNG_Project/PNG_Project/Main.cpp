//Set to be the entry point of the engine for now
#include "Engine.h"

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
    //IMGUI IMPLEMENTATION ENDS HERE///////////////////////////////////////////////////////////////////

	// LOOP FOR NON-IMGUI WINDOW WINDOW. COMMENT OUT TILL glfwTerminate(); IF USING IMGUI//////////////
    //coreEngine.init();
    //GLHelper::init(800, 600, "PNG");
    //// Main loop
    //while (!glfwWindowShouldClose(GLHelper::ptr_window)) {
    //    glClearColor(0.2f, 0.3f, 0.3f, 0.0f);
    //    glClear(GL_COLOR_BUFFER_BIT);

    //    // Swap front and back buffers
    //    glfwSwapBuffers(GLHelper::ptr_window);

    //    // Poll for and process events
    //    glfwPollEvents();
    //    coreEngine.run();
    //}
    ////// Cleanup
    //glfwDestroyWindow(GLHelper::ptr_window);
    //glfwTerminate();
	//END OF NON-IMGUI WINDOW IMPLEMENTATION////////////////////////////////////////////////////////////

    coreEngine.unload();
   
    return 0;
}