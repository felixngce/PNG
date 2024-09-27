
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
        ImGui::CreateContext();
        IMGUI_CHECKVERSION();
        ImGui::StyleColorsDark();
        ImGui_ImplOpenGL2_Init();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        /*************/
    }
    
    
    void gui::begin(){
        /******** Render here *******/

        /* Random ImGui code here -
        To create a new window and output text
        //Will test out shifting this part to Debug
        */
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("ImGui Debugging Window");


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

        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        /* End of Random ImGui code chunk*/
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