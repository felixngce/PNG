/* Include headers */
#include "ImGui/imgui.h"
#include "Debug.h"
#include <fstream>
#include <chrono>
#include <exception>
#include <iostream>
/* Assertion Code */
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
// Use (void) to silence unused warnings.
#define assertm(exp, msg) assert(((void)msg, exp))
/* Some functions to use */
//int DeltaTime() {
//
//	//Create and start time
//	Debug::Delta deltaTimeMain;
//
//	
//	//Count the time
//	auto duration_ms = deltaTimeMain.elapsed();
//	std::cout << "Elapsed: " << duration_ms << " milliseconds." << std::endl;
//}

/* Test Assert within pngDebug */
void pngDebug::testAssert() {
	assert( 1 == 1); //System Start
	//std::cout << "System Started\n";

	assert((void("void helps to avoid 'unused value' warning"), 2 * 2 == 4)); //A lil confused on the void, testing
	//std::cout << "System Running\n";
	
	/* The two lines below will kill the program here with an assertion error.*/
	/*
	assert(8 == 1); //System Start
	std::cout << "System Started\n";
	*/
	

	//std::cout << lastRender << std::endl;
}
char txt_green[] = "text green";
char txt_def[] = "text default";

//Overloaded function output, taking in string and const char*
void pngDebug::output(const char * string,  int r, int g, int b) {
    
	ImGuiStyle* style = &ImGui::GetStyle();
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, g, b, 255));
	
	//ImGui::InputText("##text1", txt_green, sizeof(txt_green));
	ImGui::Text(string);
	ImGui::PopStyleColor();
}
//Overloaded function output, taking in string and const char*
void pngDebug::output(std::string string, int integerInput, int r, int g, int b) {
    if (integerInput != INT_MIN) {
        //replace% d with integerInput

    }
	ImGuiStyle* style = &ImGui::GetStyle();
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(r, g, b, 255));

	//ImGui::InputText("##text1", txt_green, sizeof(txt_green));
	ImGui::Text(string.c_str());
	ImGui::PopStyleColor();

}

void pngDebug::catching(){
    try {
        throw;
    }
    catch (const std::runtime_error& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (const std::out_of_range& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const std::exception& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();

        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const int& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);

        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const char e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const char* e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const std::string& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (...) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);

        // Write to the file
        MyLogger << "Unknown System Error";
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
}