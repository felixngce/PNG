#pragma once
#include <string>

//This file is used for debug info for the engine, like framerate, delta time etc..

//Create debug macro function, call the function whenever need debug usage

//Handler to take all the debug message and print all together 

namespace pngDebug {
	/* To change to utilising components and entities */
	struct delta {
	public: 
		int elapsed() {
			return time;
		}

	protected:
		int time = 0; //seconds
		int milliseconds = time * 100; //milliseconds
	};

	/* To Do For Debugging 
	- Create the logger
		- What does the logger do -> Eg. "System Start" "System End"
		- 
	QN: Where is the logger written.... Since the output will be different, can we call it in different places? Or must combine the code within one File Eg. Debug;
	
	- Create the exception handling functions 
		- To print out necessary data
		- To smoothly exit the program

	- Prefer using assert... Program dont need to exit smoothly, but needs to end
	*/
	
	void testAssert();
	


	void output(const char* string, int r = 255, int g =255, int b = 255);
	void output(std::string string, int integerInput = INT_MIN, int r = 255, int g =255, int b = 255);
	void catching();
	//void exceptionCatch( FunctionName)
}