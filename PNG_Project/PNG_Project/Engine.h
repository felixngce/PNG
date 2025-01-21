#pragma once

//Base class for the game engine, engine is used to control different system

/* Start Header
*****************************************************************/
/*!
\file Engine.h
\author		Harriman Yuen, 2301447, harriman.yuen
\co-author  Yu XiaoTing, 2301512, xiaoting.yu
			Sherrayne Chloe Tay, 2301525, tay.h
			Gabriel Peh, 2301454, peh.j
			Felix Ng Chin Ee, 2301432, f.ng
			Soo En Serene, 2301500, s.enserene
\par		harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu,
			tay.h@digipen.edu,
			peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date		Nov 30, 2024
\
\brief This contains declarations and implementations of classes and
functions as well as the calling of other functions to be run.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include <GLFW/glfw3.h>

#include "Physics.h"
#include "Factory.h"
#include "File.h"
#include "Serialization.h"
#include "Window.h"
#include "NewInputHandler.h"
#include "Assets.h"
#include "Events.h"
#include "SystemManager.h"
#include "GuiFile.h"
#include "Camera.h"
#include "CurrentContext.h"
#include "SceneManager.h"


namespace png {

	extern char globalText[256];
	extern float globalTextSizeX;
	extern float globalTextSizeY;
	extern float globalRed;
	extern float globalGreen;
	extern float globalBlue;
	extern float globalAlpha;


	class assetsManagerType;
	
	enum engineStateType {
		kError,
		kOk
	};

	enum engineModeType {
		kPlay,
		kPause,
		kStop
	};

	class engineType
	{

	public:
		
		engineType() : running{}, window{}, componentFactory{}, systemManager{ componentFactory, assetsManager, sceneManager }, eventManager{ componentFactory, sceneManager },
			phySystemInstance{ componentFactory }, sceneManager {componentFactory} {}
		engineStateType init();
		void run();
		void unload();
		void quit();

		bool engineRunning();


		engineModeType getEngineMode() { return engineMode; } 
		void setEngineMode(engineModeType mode) { engineMode = mode;}

		//TODO: Put in imgui layer
		static entityType getSelectedEntity() { return selectedEntity; }
		static void setSelectedEntity(entityType entity) { selectedEntity = entity; }
	
		static glm::mat4 viewMatrix() {
			return camera.getViewMatrix();
		}
		static glm::mat4 projectionMatrix() {
			return camera.getProjectionMatrix();
		}
		static void screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight) {
			camera.screenToWorldCoords(x, y, screenWidth, screenHeight);
		}
		static void setCameraPosition(float x, float y) {
			camera.setPosition(x, y);
		}
		static void getCameraPosition(float& x, float& y) {
			glm::vec3 pos = camera.getPosition();
			x = pos.x;
			y = pos.y;
		}

		static float getOrthographicSize() {
			return camera.getOrthographicSize();
		}

		static void setOrthographicSize(float size) {
			camera.setOrthographicSize(size);
		}
		//////
		//TODO: Put in public context
		static ImVec2 getAvailableSize() { return ImGui::GetContentRegionAvail();}
		static ImVec2 getWindowPosition() { return ImGui::GetCursorScreenPos(); }
		static ImVec2 windowPos;
		static ImVec2 windowSize;
		///////////
		
		
		

	private:
		bool running{};
		static Camera camera;
		static entityType selectedEntity;
		engineModeType engineMode{};
		///////////////
		physicsSystem phySystemInstance;//Why is this here???
		GLHelper* window;

		factoryType componentFactory;
		//HUDSystem levelEditor;
		assetsManagerType assetsManager;
		systemManagerType systemManager;
		sceneManagerType sceneManager;
		eventManagerType eventManager;
		currentContextType& currentContext = currentContextType::getInstance();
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

