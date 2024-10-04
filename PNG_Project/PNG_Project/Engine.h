#pragma once

//Base class for the game engine, engine is used to control different system
#include <GLFW/glfw3.h>

#include "Physics.h"
#include "Factory.h"
#include "File.h"
#include "Serialization.h"
#include "Window.h"
#include "InputHandler.h"
#include "Assets.h"



namespace png {

	class assetsManagerType;
	
	enum engineStateType {
		kError,
		kOk
	};

	class engineType
	{

	public:
		
		engineType() : running{}, window{}, componentFactory{}, systemManager {} {}
		engineStateType init();
		void run();
		void unload();
		void quit();

		bool engineRunning();

		static entityType getSelectedEntity() { return selectedEntity; }
		static void setSelectedEntity(entityType entity) { selectedEntity = entity; }
		static bool isBackgroundSet() { return setBackground; }
		static bool isDebug() { return setDrawDebug; }
		//static entityType selectedEntity;

	private:
		bool running{};
		
		GLHelper* window;
		factoryType componentFactory;

		static entityType selectedEntity;
		static bool setBackground;
		static bool setDrawDebug;
		assetsManagerType assetsManager;
		systemManagerType systemManager;
	};

	class FPSControlType {
	public:
		void start();
		void end();
		double getElapsedTime();
		double getCurrentTime();
		double getFPS();
		static FPSControlType& getInstance() { static FPSControlType instance; return instance; }
	private:
		FPSControlType()
			: startTime(0.0), endTime(0.0), elapsedTime(0.0),
			frameCount(0), totalElapsedTime(0.0), FPS(0.0),
			targetFrameTime(1 / 60.0) {}
		const double targetFrameTime{ 1 / 60.0 };
		double startTime;
		double endTime;
		double elapsedTime;
		int frameCount;
		double totalElapsedTime;
		double FPS;
	};


}

