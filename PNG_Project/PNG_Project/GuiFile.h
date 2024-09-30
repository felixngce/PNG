#pragma once

/* Include headers */

//#include "Debug.h"
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>


#include <iostream>
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))


namespace gui {
    void init(GLFWwindow* window);
    void load();
    void begin(const char * windowName);
    void end();
    void render();
    void unload();

}