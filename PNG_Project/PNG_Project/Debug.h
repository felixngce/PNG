/* Start Header
*****************************************************************/
/*!
\file Debug.h
\author Soo En Serene, s.enserene, 2301500
\par s.enserene@digipen.edu (100%)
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

/* To Do For Debugging
- Create the logger
	- What does the logger do -> Eg. "System Start" "System End"
	QN: Where is the logger written.... Since the output will be different, can we call it in different places? Or must combine the code within one File Eg. Debug;
	- To print out necessary data
	- To smoothly exit the program should there be an error
	- Consider using assert... Program dont need to exit smoothly, but needs to end
	//void testAssert(...); To do function

*/
#pragma once
#ifndef DEBUG_H
#define DEBUG_H
#include <string>
#include <vector>
#include <type_traits>
//This file is used for debug info for the engine, like framerate, delta time etc..

//Create debug macro function, call the function whenever need debug usage

//Handler to take all the debug message and print all together 
#include <iostream>

namespace pngDebug {
	/* To change to utilising components and entities */
	class InitOutput {
	public:
		void addOutput(std::string);
		void addOutput(const char*);
		void addOutput(std::vector<std::string> initStrings);
		void deleteOutput(unsigned int);
		void clearOutput();
		static InitOutput& getOutput() { 
			static InitOutput output; 
			return output; 
		}
		std::vector<std::string> getStrings() { 
			return initStrings; 
		}
		const double timeToClear = 0.003; //clear the previous output after 0.1 seconds

	private:
		InitOutput() = default;
		std::vector<std::string> initStrings;
	};
	class EntityDetails {
	public:
		void addOutput(std::string);
		void addOutput(const char*);
		void addOutput(std::vector<std::string> entityDets);
		void deleteOutput(unsigned int);
		void clearOutput();
		static EntityDetails& getOutput() {
			static EntityDetails entity;
			return entity;
		}
		std::vector<std::string> getStrings() {
			return EntityDets;
		}
		const double timeToClear = 0.003; //clear the previous output after 0.1 seconds

	private:
		EntityDetails() = default;
		std::vector<std::string> EntityDets;
	};

	
	/*!***********************************************************************
	\brief
	Checks a value for the user and interrupts the program if the 
	output is not what the user thought.
	However, they have to be of the same type / can be compared with == and !=
	/Will expand this in the future.
	\param[in] firstParam
	Check if this param is equal or not equal to secondParam
	\param[in] equalTo
	decides whether the user wants to check for not equal or equal
	true for equal and false for not equal
	\param[in] secondParam
	Check if this param is equal or not equal to firstParam
	\return
	True/False 
	*************************************************************************/
	template <typename T, typename N>
	bool checkThisForMe(T firstParam, bool equalTo, N secondParam) {
		if (std::is_same<T, N>::value) {
			if (equalTo) {
				assert(firstParam == secondParam);
				return true;//Optional true / false returned in case they want to use it.
			}
			else if (!equalTo) {
				assert(firstParam != secondParam);
				return true;//Optional true / false returned in case they want to use it.
			}
		}
		else {
			if (equalTo) {
				assert(typeid(firstParam).name() == typeid(secondParam).name());
				return false;
			}
			else if (!equalTo)
				return true;
		}
		(void)firstParam;
		(void)secondParam;
		return false; //Optional true / false returned in case they want to use it.
	}

	void output(const char* string, int r = 255, int g=255, int b = 255);
	void output(std::string string, int integerInput = INT_MIN, int r = 255, int g = 255, int b = 255);
	void output(size_t integerInput, std::string string, int r = 255, int g = 255, int b = 255);
	void output(std::string string, bool w);
	void output(std::string string, double doubleInput = LONG_MIN, int r = 255, int g =255, int b = 255);
	void catching();
}

#endif