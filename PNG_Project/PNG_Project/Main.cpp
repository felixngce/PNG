//Set to be the entry point of the engine for now

#include <GLFW/glfw3.h>

//temp
#include "Engine.h"
#include "Matrix3x3.h"
#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl2.h"
#include "Window.h"

using namespace png;

int main() {
    GLFWwindow* window;
    GLFWwindow* ImGuiWindow;
    engine coreEngine{};

    coreEngine.init();

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* ImGui Init */
    ImGui::CreateContext();

    IMGUI_CHECKVERSION();
    ImGui::StyleColorsDark();
    ImGui_ImplOpenGL2_Init();
    ImGui_ImplGlfw_InitForOpenGL(window, true);

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
 
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window) && coreEngine.engineRunning())
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        /* Random ImGui code here -
        To create a new window and output text 
        //Will test out shifting this part to Debug
        */
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("ImGui Debugging Window");
        ImGui::Text("Any Debugging Output");
        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        /* End of Random ImGui code chunk*/
        /* Random Call debug code here;
        */
        pngDebug::testAssert();

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();

        //temp
        coreEngine.run();
    }

    /* Create object for math matrix and testing */
    Matrix3x3 matrix3x3;
    matrix3x3.TestMyMath();

    /* Random ImGui code chunk 2 -
    To close the instance */
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    /* End of Random ImGui code chunk 2 */


    glfwTerminate();
    return 0;
}