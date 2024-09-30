#pragma once

//Base class for the game engine, engine is used to control different system
#include <GLFW/glfw3.h>

#include "Physics.h"
#include "Factory.h"
#include "File.h"
#include "Serialization.h"
#include "Window.h"



namespace png {
	enum engineStateType {
		kError,
		kOk
	};
	
	class engineType
	{
	public:
		const double targetFrameTime{ 1 / 60.0 };
		
		engineType() : window{}, physicSys {}, componentFactory{ fileManager }, fileManager{} {}
		engineStateType init();
		void run();
		void unload();
		void quit();

		bool engineRunning();
	private:
		bool running;
		
		GLHelper* window;
		fileManagerType fileManager;
		physicsSystem physicSys;
		factoryType componentFactory;
		

		//All the system that engine control
	};

}

