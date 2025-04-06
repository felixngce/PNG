/* Start Header
*****************************************************************/
/*!
\file Debug.cpp
\author Soo En Serene, s.enserene, 2301500 (100%)
\par s.enserene@digipen.edu
\date Sept 21, 2024
\brief This contains implementations of functions required for
Debugging and Logging to a file via a try-catch. It also contains 
some functions utilising ImGui for printing output in place of 
std::cout. More functions are to be implemented.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/


#ifndef DEBUG_CPP
#define DEBUG_CPP


/* Include headers */
#include "ImGui/imgui.h"
#include "Debug.h"
#include <fstream>
#include <chrono>
#include <exception>
#include <iostream>
#include <cstdlib>   // for std::getenv
#include <direct.h>   // for _mkdir (Windows-specific)
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))

/* Some functions to make * /
1. Concat strings function to be made
2. << Overload operator to concat strings  
3. Better the output functions so its easier
4. Consider how to make functions more multi-use
5. Making a class for the datatype initStrings containing more than just that.
6. An overload function [] to access initStrings.
7. To do: pngDebug::testAssert(); //Testing For Any Errors eg. Engine not started etc within a function


/* Test Assert within pngDebug */

void pngDebug::InitOutput::addOutput(std::string s) {
    initStrings.push_back(s);
}
void pngDebug::InitOutput::addOutput(const char * s) {
    std::string string = "";
    for (int i = 0; i < strlen(s); i++) {
        string += s[i];
    }
    initStrings.push_back(string);
}
void pngDebug::InitOutput::addOutput(std::vector<std::string> initString) {
    for (std::string s : initString) {
        initStrings.push_back(s);
    }
}
void pngDebug::InitOutput::clearOutput() {
     initStrings.clear();
}

void pngDebug::InitOutput::deleteOutput(unsigned int i) {
    if (i < initStrings.size()) { // Check for out of range
        initStrings.erase(initStrings.begin() + i); //Delete the number 
    }
    else {
        throw std::out_of_range("Deletion from ImGui Init out of range");
    }
}



void pngDebug::EntityDetails::addOutput(std::string s) {
    EntityDets.push_back(s);
}
void pngDebug::EntityDetails::addOutput(const char * s) {
    std::string string = "";
    for (int i = 0; i < strlen(s); i++) {
        string += s[i];
    }
    EntityDets.push_back(string);
}
void pngDebug::EntityDetails::addOutput(std::vector<std::string> entity) {
    for (std::string s : entity) {
        EntityDets.push_back(s);
    }
}
void pngDebug::EntityDetails::clearOutput() {
     EntityDets.clear();
}

void pngDebug::EntityDetails::deleteOutput(unsigned int i) {
    if (i < EntityDets.size()) { // Check for out of range
        EntityDets.erase(EntityDets.begin() + i); //Delete the number 
    }
    else {
        throw std::out_of_range("Deletion from ImGui Init out of range");
    }
}
//Overloaded function output, taking in string and const char*
void pngDebug::output(const char * string,  int r, int g, int b) {
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, g, b, 255));
	ImGui::Text(string);
	ImGui::PopStyleColor();
}
//Overloaded function output, taking in string and const char*
void pngDebug::output(std::string string, int integerInput, int r, int g, int b) {
    if (integerInput != INT_MIN) { //If not default input
        if (string.empty()) {
            return;
        }
        //replace% d with integerInput
        std::string input = std::to_string(integerInput);
        while (string.find("%d") != std::string::npos) {
            string.replace(string.find("%d"), 2, input);
        }

    }

	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, g, b, 255));
	ImGui::Text(string.c_str());
	ImGui::PopStyleColor();

}

void pngDebug::output(size_t integerInput, std::string string, int r, int g, int b) {
    if (integerInput != INT_MIN) { //If not default input
        if (string.empty()) {
            return;
        }
        //replace% d with integerInput
        std::string input = std::to_string(integerInput);
        while (string.find("%d") != std::string::npos) {
            string.replace(string.find("%d"), 2, input);
        }

    }

    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, b, g, 255));
    ImGui::Text(string.c_str());
    ImGui::PopStyleColor();

}
//Overloaded function output, taking in string and const char*
void pngDebug::output(std::string string, bool w) {
    if (w) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
        ImGui::Text(string.c_str());
        ImGui::PopStyleColor();
    }
    
}

//Overloaded function output, taking in string and const char*
void pngDebug::output(std::string string, double integerInput, int r, int g, int b) {
    if (integerInput != LONG_MIN) { //If not default input
        if (string.empty()) {
            return;
        }
        //replace% d with integerInput
        std::string input = std::to_string(integerInput);
        while (string.find("%d") != std::string::npos) {
            string.replace(string.find("%d"), 2, input);

        }
    }

    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, g, b, 255));
    ImGui::Text(string.c_str());
    ImGui::PopStyleColor();

}


//template <typename T, typename N>
//bool pngDebug::checkThisForMe(T firstParam, bool equalTo, N secondParam) {
//
//}

std::string getCurrentTime() {
    // Get current time as a time_point
    auto now = std::chrono::system_clock::now();

    // Convert to time_t for easier formatting
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);

    // Buffer for the time string
    char buffer[26]; // Sufficient size for ctime_s

    // Use ctime_s to safely convert time_t to a string
    if (ctime_s(buffer, sizeof(buffer), &now_c) == 0) {
        return std::string(buffer); // ctime_s does not add a newline
    }
    else {
        return "Error getting current time.";
    }
}

void pngDebug::catching(){
    // Get the "APPDATA" environment variable, which corresponds to AppData\Roaming
    char* appDataPath = nullptr;
    size_t requiredSize = 0;

    // Safely get the APPDATA environment variable
    errno_t err = _dupenv_s(&appDataPath, &requiredSize, "APPDATA");
    if (err != 0 || appDataPath == nullptr)
    {
        std::cerr << "Error: Could not retrieve APPDATA environment variable.\n";
        return;
    }

    // Build a path like: C:\Users\<User>\AppData\Roaming\MyApp\mydata.txt
    std::string directory = std::string(appDataPath) + "\\Libra";
    std::string filePath = directory + "\\Logs.txt";

    // Create the directory (ignore the error if it already exists)
    _mkdir(directory.c_str());
   
    try {
        throw;
    }
    catch (const std::runtime_error& e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (const std::out_of_range& e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const std::exception& e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        std::string s = e.what();

        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const int& e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);

        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const char e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const char* e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        // Write to the file
        MyLogger << getCurrentTime();
        MyLogger << e;
        MyLogger << std::endl;
        // Close the file
        MyLogger.close();
    }
    catch (const std::string& e) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (...) {
        // Create and open a text file
        std::ofstream MyLogger(filePath, std::ios_base::app);

        // Write to the file
        MyLogger << "Unknown System Error";
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
}


//void pngDebug::testAssert(...) { //To do function
//	assert( 1 == 1); //System Start
//	assert((void("void helps to avoid 'unused value' warning"), 2 * 2 == 4)); //A lil confused on the void, testing
//}

#endif