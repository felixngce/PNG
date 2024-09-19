#include "ImGui/imgui.h"
#include "Debug.h"

#include <iostream>

int DeltaTime() {

	//Create and start time
	Debug::Delta deltaTimeMain;

	
	//Count the time
	auto duration_ms = deltaTimeMain.elapsed();
	std::cout << "Elapsed: " << duration_ms << " milliseconds." << std::endl;
}