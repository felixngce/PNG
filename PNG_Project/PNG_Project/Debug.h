#pragma once

//This file is used for debug info for the engine, like framerate, delta time etc..

//Create debug macro function, call the function whenever need debug usage

//Handler to take all the debug message and print all together 

namespace Debug {
	struct Delta {
	public: 
		int elapsed() {
			return time;
		}

	protected:
		int time = 0; //seconds
		int milliseconds = time * 100; //milliseconds
	
	};
	
}