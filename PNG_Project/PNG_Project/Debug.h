/* Start Header
*****************************************************************/
/*!
\file Debug.h
\author Soo En Serene, s.enserene, 2301500
\par s.enserene@digipen.edu
\date Sept 21, 2024
\brief This contains declarations of functions required for
Debugging and Logging to a file via a try-catch. It also contains
some functions utilising ImGui for printing output in place of
std::cout. More functions are to be implemented.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#pragma once
#ifndef DEBUG_H
#define DEBUG_H
#include <string>
#include <vector>

//This file is used for debug info for the engine, like framerate, delta time etc..

//Create debug macro function, call the function whenever need debug usage

//Handler to take all the debug message and print all together 

namespace pngDebug {
	/* To change to utilising components and entities */
	class InitOutput {
	public:
		void addOutput(std::string);
		void addOutput(std::vector<std::string> initStrings);
		void deleteOutput(unsigned int);
		void clearOutput();
		static InitOutput& getOutput() { static InitOutput output; return output; }
		std::vector<std::string> getStrings() { return initStrings; }
		const double timeToClear = 0.001; //clear the previous output after 0.1 seconds

	private:
		InitOutput() = default;
		std::vector<std::string> initStrings;
	};

	/* To Do For Debugging 
	- Create the logger
		- What does the logger do -> Eg. "System Start" "System End"
		QN: Where is the logger written.... Since the output will be different, can we call it in different places? Or must combine the code within one File Eg. Debug;
		- To print out necessary data
		- To smoothly exit the program should there be an error	
		- Consider using assert... Program dont need to exit smoothly, but needs to end
		//void testAssert(...); To do function

	*/
	void output(const char* string, int r = 255, int g=255, int b = 255);
	void output(std::string string, int integerInput = INT_MIN, int r = 255, int g =255, int b = 255);
	void catching();
}

#endif