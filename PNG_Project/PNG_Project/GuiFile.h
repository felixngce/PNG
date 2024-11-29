/* Start Header
*****************************************************************/
/*!
\file GuiFile.h
\author Soo En Serene, s.enserene, 2301500
\par s.enserene@digipen.edu
\date Sept 21, 2024
\brief This contains declarations of functions utilising ImGui
for Init, Render and such. More functions are to be implemented
as more ImGui functions are being used.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#pragma once

/* Include headers */

#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

#include "Factory.h"
#include "Events.h"
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))


namespace gui {
    class contentBrowserPanel {
    public:
        contentBrowserPanel();
        void fileExplorer(png::factoryType& factoryRf, png::eventManagerType& eventManagerRf);
        std::string getCurrSceneName() { return currSceneName; }
    private:
        std::filesystem::path mCurrentDirectory;
        static std::string currSceneName;
    private:
    };
    void init(GLFWwindow* window);
    void load();
    void run();
    void font();
    void styles();
    void begin(const char* windowName);
    //void fileExplorer();
    void beginWMenu(const char* windowName);
    void end();
    void render();
    void unload();
    std::vector<float> getWindowSize();


     
}