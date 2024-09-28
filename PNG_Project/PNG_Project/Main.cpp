//Set to be the entry point of the engine for now
#include "Engine.h"

#include <iostream>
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
    FPSControlType& fpsControl = FPSControlType::getInstance();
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
        fpsControl.start();

        coreEngine.run();

        //End Time of Game loop. Always at the bottom
        fpsControl.end();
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