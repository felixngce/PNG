//Set to be the entry point of the engine for now
#include "Engine.h"

#include <iostream>
#include <thread>
#include <chrono>

#include "Matrix3x3.h"
#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl2.h"
#include "Window.h"
using namespace png;

int main() {
    engineType coreEngine{};
    // Set error callback (optional but useful for debugging)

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

    GLHelper::init(800, 600, "PNG");

    // Initialize GLHelper and other components
    //GLHelper::init(GLHelper::width, GLHelper::height, "PNG");

    //engineType coreEngine{};
    //coreEngine.init();

    // Main loop
    //while (!glfwWindowShouldClose(GLHelper::ptr_window)) {
    //    glClearColor(0.2f, 0.3f, 0.3f, 0.0f);
    //    glClear(GL_COLOR_BUFFER_BIT);

    //    // Swap front and back buffers
    //    glfwSwapBuffers(GLHelper::ptr_window);

    //    // Poll for and process events
    //    glfwPollEvents();
    //    coreEngine.run();
    //}

    //// Cleanup
    //glfwDestroyWindow(GLHelper::ptr_window);
    //glfwTerminate();
    //return 0;
//}
    ///* Initialize the library */
    //if (!glfwInit())
    //    return -1;

    ///* Create a windowed mode window and its OpenGL context */
    //window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    //if (!window)
    //{
    //    glfwTerminate();
    //    return -1;
    //}

    ///* ImGui Init */
    ////ImGui::CreateContext();

    //IMGUI_CHECKVERSION();
    ///*ImGui::StyleColorsDark();
    //ImGui_ImplOpenGL2_Init();
    //ImGui_ImplGlfw_InitForOpenGL(window, true);*/

    ///* Make the window's context current */
    //glfwMakeContextCurrent(window);
 
    ///* Loop until the user closes the window */
    //while (!glfwWindowShouldClose(window) && coreEngine.engineRunning())
    //{
    //    /* Render here */
    //    glClear(GL_COLOR_BUFFER_BIT);

    //    /* Random ImGui code here -
    //    To create a new window and output text 
    //    //Will test out shifting this part to Debug
    //    */
    //   /* ImGui_ImplOpenGL2_NewFrame();
    //    ImGui_ImplGlfw_NewFrame();
    //    ImGui::NewFrame();

    //    ImGui::Begin("ImGui Debugging Window");
    //    ImGui::Text("Any Debugging Output");
    //    ImGui::End();

    //    ImGui::Render();
    //    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());*/
    //    /* End of Random ImGui code chunk*/
    //    /* Random Call debug code here;
    //    */
    //    pngDebug::testAssert();

    //    /* Swap front and back buffers */
    //    glfwSwapBuffers(window);

    //    /* Poll for and process events */
    //    glfwPollEvents();

    //    //temp
    //    coreEngine.run();
    //}

    coreEngine.unload();
    ///* Create object for math matrix and testing */
    //Matrix3x3 matrix3x3;
    //matrix3x3.TestMyMath();

    ///* Random ImGui code chunk 2 -
    //To close the instance */
    ///*ImGui_ImplOpenGL2_Shutdown();
    //ImGui_ImplGlfw_Shutdown();
    //ImGui::DestroyContext();*/
    ///* End of Random ImGui code chunk 2 */


    return 0;
}
    //glfwTerminate();
    //return 0;
//}