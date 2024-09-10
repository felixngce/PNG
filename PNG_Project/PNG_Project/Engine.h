#pragma once

//Base class for the game engine, engine is used to control different system

#include "Physics.h"

namespace png {
	class engine
	{
	public:
		engine() : running{ true }, physicSys{} {};
		void run();
		void quit();
	private:
		bool running;
		physicsSystem physicSys;
		//All the system that engine control
	};

}

