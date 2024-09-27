/* Include headers */
#include "ImGui/imgui.h"
#include "Debug.h"
#include <iostream>
#include <chrono>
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
