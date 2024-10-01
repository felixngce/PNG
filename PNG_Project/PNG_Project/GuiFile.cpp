
#pragma once

/* Include headers */

//#include "Debug.h"
#include "GuiFile.h"



#include <iostream>
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))


//namespace gui{
    void gui::init(GLFWwindow* window) {
        /* ImGui Init */
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();

        ImGui::StyleColorsDark();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.FontGlobalScale = 2.0f;

        //std::cout << "ENGINE CPP : \n" << window<< std::endl;
        
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        //ImGui_ImplOpenGL2_Init();
        ImGui_ImplOpenGL3_Init("#version 450");
       

        //IMGUI_CHECKVERSION();
        //ImGui::CreateContext();

        //ImGui::StyleColorsDark();
        //ImGuiIO& io = ImGui::GetIO();
        //io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

        //std::cout << "ENGINE CPP : \n" << window << std::endl;
        //ImGui_ImplGlfw_InitForOpenGL(window, true);
        ////ImGui_ImplOpenGL2_Init();
        //ImGui_ImplOpenGL3_Init("#version 450");
        /*************/
    }
    void gui::load() {
        /******** Render here *******/

        /* Random ImGui code here -
        To create a new window and output text
        //Will test out shifting this part to Debug
        */
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();


    }
    
    void gui::begin(const char * windowName){
        /******** Render here *******/

        /* Random ImGui code here -
        To create a new window and output text
        //Will test out shifting this part to Debug
        */
     
        ImGui::Begin(windowName);


    }
    
    void gui::end() {
        /******** Render here *******/

        /* Random ImGui code here -
        To create a new window and output text
        //Will test out shifting this part to Debug
        */
        /*ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("ImGui Debugging Window");
        ImGui::Text("Any Debugging Output");*/

        /* End of Random ImGui code chunk*/

        ImGui::End();

    }

    void gui::render() {
        /******** Render here *******/

        /* Random ImGui code here -
        To create a new window and output text
        //Will test out shifting this part to Debug
        */
        /*ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("ImGui Debugging Window");
        ImGui::Text("Any Debugging Output");*/

        /* End of Random ImGui code chunk*/

        ImGui::Render();

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    }
    void gui::unload() {
        ImGui_ImplGlfw_Shutdown();
        ImGui_ImplOpenGL3_Shutdown();

        ImGui::DestroyContext();

    }
    //void showWelcomePopu(bool* p_open){
    //    //The window gets created here. Passing the bool to ImGui::Begin causes the "x" button to show in the top right of the window. Pressing the "x" button toggles the bool passed to it as "true" or "false"
    //    //If the window cannot get created, it will call ImGui::End
    //    if (!ImGui::Begin("Welcome", p_open)){
    //        ImGui::End();
    //    } else {
    //        ImGui::Text("Welcome");
    //        ImGui::End();
    //    }
    //}
//}