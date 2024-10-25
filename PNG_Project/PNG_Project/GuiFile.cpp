/* Start Header
*****************************************************************/
/*!
\file GuiFile.cpp
\author Soo En Serene, s.enserene, 2301500
\par s.enserene@digipen.edu
\date Sept 21, 2024
\brief This contains implementations of functions utilising ImGui 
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
#include "GuiFile.h"
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))


void gui::init(GLFWwindow* window) {//Initialise ImGui //ImGui functions should only be called after this
    /* ImGui Init */
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui::StyleColorsDark();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.FontGlobalScale = 1.0f;
    //gui::font();
    

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 450");
    /*************/

}
void gui::font() {
    ImGuiIO& io = ImGui::GetIO();
    float fontSize = 10.0f;// *2.0f;
    io.Fonts->AddFontFromFileTTF("../Extern/Assets/OpenSans-Bold.ttf", fontSize);
    io.FontDefault = io.Fonts->AddFontFromFileTTF("../Extern/Assets/OpenSans-Regular.ttf", fontSize);
}

void gui::load() { //Load the ImGui //ImGui functions should only be called after this
    /******** This is called to define the start of a new frame *******/
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

}
    
void gui::begin(const char * windowName){ // Define the start of a window with window title
    /* ImGui code here -
    To create a new window and output text
    */
    ImGui::Begin(windowName);

}
    
void gui::end() { //Define the end of a window.
    ImGui::End();
}

void gui::render() { //Call render here. This should only be called once. 
    /******** Render here *******/
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
void gui::unload() { //Unload the ImGui //ImGui Functions should not be called after this.
    ImGui_ImplGlfw_Shutdown();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
}