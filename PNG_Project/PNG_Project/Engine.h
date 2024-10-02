#pragma once

//Base class for the game engine, engine is used to control different system
#include <GLFW/glfw3.h>

#include "Physics.h"
#include "Factory.h"
#include "File.h"
#include "Serialization.h"
#include "Window.h"
#include "InputHandler.h"

namespace png {
	enum engineStateType {
		kError,
		kOk
	};

	class engineType
	{
	public:
		const double targetFrameTime{ 1 / 60.0 };

		engineType() : window{}, componentFactory{ fileManager }, fileManager{} {

		}
		engineStateType init();
		void run();
		void unload();
		void quit();

		bool engineRunning();

		static entityType getSelectedEntity() { return selectedEntity; }
		static bool isBackgroundSet() { return setBackground; }
	private:
		bool running;

		GLHelper* window;
		fileManagerType fileManager;
		factoryType componentFactory;

		static entityType selectedEntity;
		static bool setBackground;
	};

	class FPSControlType {
	public:
		void start();
		void end();
		double getElapsedTime();
		double getCurrentTime();
		static FPSControlType& getInstance() { static FPSControlType instance; return instance; }
	private:
		FPSControlType() = default;
		const double targetFrameTime{ 1 / 60.0 };
		double startTime;
		double endTime;
		double elapsedTime;
	};

}

