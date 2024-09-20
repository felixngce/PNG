#pragma once

//Base class for the game engine, engine is used to control different system

#include "Physics.h"

//temp
#include "Factory.h"

namespace png {
	class engine
	{
	public:
		engine() : physicSys{}, componentFactory{} {};
		void init();
		void run();
		void quit();

		bool engineRunning();
	private:
		bool running;
		physicsSystem physicSys;
		factoryType componentFactory;

		//All the system that engine control
	};

}

