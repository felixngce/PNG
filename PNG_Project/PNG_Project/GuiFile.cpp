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
#include "File.h"
#include <filesystem>
#include <rapidjson/document.h>

#include "CurrentContext.h"
#include "Debug.h"
#include "Events.h"
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))
static std::filesystem::path assetsPath = "../Extern/Assets";
std::string gui::contentBrowserPanel::currSceneName = "";
extern std::vector<std::size_t> entitiesArr{};

//Constructor of contentBrowserPanel class
gui::contentBrowserPanel::contentBrowserPanel() : mCurrentDirectory{ assetsPath } { }

void gui::init(GLFWwindow* window) {//Initialise ImGui //ImGui functions should only be called after this
    /* ImGui Init */
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    //ImGui::StyleColorsLight();

    

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigDebugIsDebuggerPresent = true;
  
    io.FontGlobalScale = 1.0f;
    gui::styles();
    

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 450");
    /*************/

}
#include <vector>
void gui::run() {





}
void gui::font() {
    ImGuiIO& io = ImGui::GetIO();
    float fontSize = 10.0f;
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    io.Fonts->AddFontFromFileTTF("../Extern/Assets/OpenSans-Bold.ttf", fontSize);
    io.FontDefault = io.Fonts->AddFontFromFileTTF("../Extern/Assets/OpenSans-Regular.ttf", fontSize);
}

void gui::styles() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 5.3f;
    style.FrameRounding = 2.3f;
    style.ScrollbarRounding = 0;
    style.Colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 0.90f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.19f, 0.19f, 0.25f, 1.00f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.05f, 0.10f, 0.85f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.70f, 0.70f, 0.70f, 0.65f);
    style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.00f, 0.00f, 0.01f, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.90f, 0.80f, 0.80f, 0.40f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.90f, 0.65f, 0.65f, 0.45f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.38f, 0.62f, 0.79f, 0.83f);
    style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.40f, 0.40f, 0.80f, 0.20f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.48f, 0.72f, 0.89f, 0.83f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.01f, 0.01f, 0.02f, 0.80f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.90f, 0.90f, 0.90f, 0.83f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.70f, 0.70f, 0.70f, 0.62f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.30f, 0.30f, 0.84f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.48f, 0.72f, 0.89f, 0.49f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.50f, 0.69f, 0.99f, 0.68f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.50f, 0.50f, 1.00f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.30f, 0.69f, 1.00f, 0.53f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.44f, 0.61f, 0.86f, 1.00f);
    style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.85f);
    style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.60f);
    style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);
    style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.00f, 0.00f, 1.00f, 0.35f);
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
    //ImGui::Begin(windowName, 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
    //ImGui::Begin(windowName, 0);
    //Uncomment to move windows
    ImGui::Begin(windowName, 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);

}
/*
Code for Assets Explorer 
*/
void gui::contentBrowserPanel::fileExplorer(png::factoryType& factoryRf, png::eventManagerType& eventManagerRf) { // Define the start of a window with window title
    /* ImGui code here -
    To create a new window and output text
    */
    (void)eventManagerRf;
    ImGui::Begin("Assets Explorer", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
    //ImGui::Begin("Assets Explorer", 0);
   
    if (mCurrentDirectory != std::filesystem::path(assetsPath) ){
        if (ImGui::Button("<-")) {
            mCurrentDirectory = mCurrentDirectory.parent_path();
        }
    }
    for (auto& directoryEntry : std::filesystem::directory_iterator(mCurrentDirectory)) {
        const auto path = directoryEntry.path();
        auto relativePath = std::filesystem::relative(path, assetsPath);
        std::string relativePathString = relativePath.string();
        if (directoryEntry.is_directory()) {
            if (ImGui::Button(relativePathString.c_str())) {
                mCurrentDirectory /= path.filename();
            }
        }
        else {
            if (ImGui::Button(relativePathString.c_str())) {
                std::string s = relativePathString.substr(0, relativePathString.find_first_of("\\"));
                if (s == "Scene") {
                    for (std::size_t i{}; i < factoryRf.getMaxEntity(); i++) {
                        if (factoryRf.getEntityCount() == 0) {
                            break;
                        }
                        if (factoryRf.entityIsActive(i)) {
                            factoryRf.removeEntity(i);
                        }
                    }
                    //componentFactory.removeEntity(selectedEntity);
                    pngDebug::output("All Objects Deleted");
                    entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
                    png::currentContextType::getInstance().getEditorContext().reloadIndex = true;
                    png::currentContextType::getInstance().getEditorContext().reloadScript = true;
                    //relativePathString.substr(relativePathString.find_last_of("\\") + 1);
                    factoryRf.deserializeAllEntity("../Extern/Assets/Scene/" + relativePathString.substr(relativePathString.find_last_of("\\") + 1));
                    std::string fileName = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
                    size_t dotPosition = fileName.find_last_of('.');

                    // Remove the extension if a dot is found
                    if (dotPosition != std::string::npos) {
                        fileName = fileName.substr(0, dotPosition);
                        currSceneName = fileName;
                    }

					

                }
                if (s == "Prefab") {
                    //relativePathString.substr(relativePathString.find_last_of("\\") + 1);
                    std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
                    factoryRf.loadPrefab(relativePathString.substr(relativePathString.find_last_of("\\") + 1));
                }
            }
        }
    }
    ImGui::End();


}
void gui::beginWMenu(const char* windowName) { // Define the start of a window with window title
    /* ImGui code here -
    To create a new window and output text
    */
    ImGui::Begin(windowName, nullptr, ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove);
    //ImGui::Begin(windowName, nullptr, ImGuiWindowFlags_MenuBar);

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

std::vector<float> gui::getWindowSize() {
    std::string filePath = "../Extern/Assets/ImGui/imgui.json";
    rapidjson::Document data; 

    
    if (png::fileManagerType::getInstance().readJSON(filePath, data)) {
        const rapidjson::Value& window_data = data["window_size"];

        //std::cout << data["window_size"].GetFloat() << std::endl; 
        std::vector<float> sizes{ window_data["max_width"].GetFloat() > window_data["max_height"].GetFloat() ? window_data["max_width"].GetFloat(): window_data["max_height"].GetFloat() , window_data["min_width"].GetFloat() < window_data["min_height"].GetFloat() ? window_data["min_width"].GetFloat() : window_data["min_height"].GetFloat() };
        return sizes;
    }
    else
        return std::vector<float>{ 1600, -1600};
}


//if (!entityObject.HasMember("Color Component") || !entityObject["Color Component"].IsObject()) {
//std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
//return;
//            }
//            const rapidjson::Value& component = entityObject["Color Component"];
//
//            if (!component.HasMember("r") || !component["r"].IsFloat()) {
//                std::cerr << "No member r" << "Function: " << __FUNCSIG__ << std::endl;
//                return;
//            }
//            data.r = component["r"].GetFloat();
//
//            if (!component.HasMember("g") || !component["g"].IsFloat()) {
//                std::cerr << "No member g" << "Function: " << __FUNCSIG__ << std::endl;
//                return;
//            }
//            data.g = component["g"].GetFloat();
//
//            if (!component.HasMember("b") || !component["b"].IsFloat()) {
//                std::cerr << "No member b" << "Function: " << __FUNCSIG__ << std::endl;
//                return;
//            }
//            data.b = component["b"].GetFloat();
//
//            if (!component.HasMember("a") || !component["a"].IsFloat()) {
//                std::cerr << "No member a" << "Function: " << __FUNCSIG__ << std::endl;
//                return;
//            }
//            data.a = component["a"].GetFloat();
