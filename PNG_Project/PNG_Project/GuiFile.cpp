
#pragma once

/* Include headers */
#include "ImGui/imgui.h"
//#include "Debug.h"
#include <iostream>
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))


namespace gui{
    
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
}