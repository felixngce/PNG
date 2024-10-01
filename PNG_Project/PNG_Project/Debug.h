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
		const double timeToClear = 0.001; //clear the previous output after 5 seconds

	private:
		InitOutput() = default;
		std::vector<std::string> initStrings;
	};

	//int main() {
	//    MyClass myObj;  // Create an object of MyClass
	//
	//    // Access attributes and set values
	//    myObj.myNum = 15;
	//    myObj.myString = "Some text";
	//
	//    // Print attribute values
	//    cout << myObj.myNum << "\n";
	//    cout << myObj.myString;
	//    return 0;
	//}

	/* To Do For Debugging 
	- Create the logger
		- What does the logger do -> Eg. "System Start" "System End"
	
	QN: Where is the logger written.... Since the output will be different, can we call it in different places? Or must combine the code within one File Eg. Debug;
	
	- Create the exception handling functions 
	- To print out necessary data
	- To smoothly exit the program

	- Prefer using assert... Program dont need to exit smoothly, but needs to end
	*/

	//class myInitOutput {       // Init
	//public:             // Access specifier
	//	static std::vector<std::string> initString() { 
	//		static std::vector<std::string> initStrings; 
	//		return initStrings; 
	//	}

	//	//static std::vector<std::string> initString;  // Attribute (vector of strings variable)
	//	//std::vector<std::string> getInitVector() {
	//	//	return initStrings;
	//	//}
	//	//std::string getInitString(int i) {
	//	//	return initStrings.at(i);
	//	//}
	//	////Overload function, allows user to input std::string as parameter
	//	//void addInitString(std::string s) {
	//	//	initStrings.push_back(s);
	//	//}
	//	////Overload function, allows user to input std::vector as parameter
	//	//void addInitString(std::vector<std::string> s) {
	//	//	for (std::string str : s) {
	//	//		initStrings.push_back(str);
	//	//	}
	//	//}

	//};
	//std::vector<std::string> myInitOutput::initString;
	void testAssert(...);
	void output(const char* string, int r = 255, int g=255, int b = 255);
	void output(std::string string, int integerInput = INT_MIN, int r = 255, int g =255, int b = 255);
	void catching();
	//void exceptionCatch( FunctionName)
}

#endif