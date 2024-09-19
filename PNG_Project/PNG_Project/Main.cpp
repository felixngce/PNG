//Set to be the entry point of the engine for now

#include <GLFW/glfw3.h>

//temp
#include "Engine.h"

using namespace png;

int main() {
    GLFWwindow* window;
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

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window) && coreEngine.engineRunning())
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();

        //temp
        coreEngine.run();
    }

    glfwTerminate();
    return 0;
}