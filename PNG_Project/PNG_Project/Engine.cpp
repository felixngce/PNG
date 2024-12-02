
/* Start Header
*****************************************************************/
/*!
\file Engine.cpp
\author Harriman Yuen, 2301447, harriman.yuen
\co-author  Yu XiaoTing, 2301512, xiaoting.yu
			Sherrayne Chloe Tay, 2301525, tay.h
			Gabriel Peh, 2301454, peh.j
			Felix Ng Chin Ee, 2301432, f.ng
			Soo En Serene, 2301500, s.enserene
\par harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu, tay.h@digipen.edu,
	 peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date Sept 20, 2024
\
\brief This contains declarations and implementations of classes and
functions as well as the calling of other functions to be run.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Engine.h"

#include <thread>
#include <chrono>
#include <filesystem>
#include <limits>
#include <chrono>
#include <algorithm>
#include <iostream>


#include "fmod.hpp"
#include "fmod_studio.hpp"
#include "fmod_errors.h"

#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "NewInputHandler.h"
#include "Assets.h"
#include "System.h"
#include "Vector3D.h"
#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "Maths.h"
#include "Rendering.h"
#include "Physics.h"
#include "Font.h"
#include "RenderBatch.h"
#include "Audio.h"
#include "ScriptEngine.h"
#include "File.h"




namespace png {



	//const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	const size_t NO_ENTITY = 5001; // or any other value that represents "none"
	float bg[3];
	entityType engineType::selectedEntity = NO_ENTITY;


	//std::string MatrixTests;
	//std::string VectorTests;
	static std::vector<std::size_t> entitiesArr{};
	static std::vector<prefabIDType> prefabArr{};
	char globalText[256];
	Vector2DType engineType::windowPos{ 0,0 };
	Vector2DType engineType::windowSize{ 0,0 };
	static float cachedCamInputWidth = 0.0f; // Cache for input width
	static bool recalculate = true;       // Trigger recalculation


	//bool itemSelected;

	Camera engineType::camera{0.f,0.f, glm::vec3(0.0f,0.0f,10.0f) };


	std::string fontPath = "../Extern/Assets/Font/BrawlerRegular.ttf";
	int fontSize = 48;
	
	std::string fontPath1 = "../Extern/Assets/Font/OpenSans-Regular.ttf";

	engineStateType engineType::init() {
		////test output is here
		///* Create object for math vector3d testing */
		//Vector3DType vector3d;
		//VectorTests += vector3d.vector3dTestCases();
		#ifdef ENABLE_EDITOR
				engineMode = kStop;
				//std::cout << "Editor Mode" << std::endl;
		#else
				engineMode = kPlay;
				//std::cout << "Game Runtime Mode" << std::endl;
		#endif

		/****Engine component Init****/
		window->init();
		camera = { static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height), glm::vec3(0.0f,0.0f,10.0f) };

		glfwMakeContextCurrent(window->ptr_window);
		glfwSwapInterval(0);
		componentFactory.init();
		assetsManager.init();
		png::physicsSystem phySystemInstancing(componentFactory);
		scriptEngineType::getInstance().init();
		systemManager.init();
		
		


		
		//input handling
		InputHandler::init(window->ptr_window);
		// Register onKeyPress as a listener for KeyEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), onKeyPress);
		// Register onMouseButtonEvent as a listener for MouseButtonEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), onMouseButtonPress);
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseMoveEvent), onMouseMove);
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), onDragAndDrop);
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseScrollEvent), onScroll);
		InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), onCurrEntityDel);
		
		GLHelper::windowStatus = window->ptr_window;
		//GLHelper::toggleFullscreen(window->ptr_window);
		
		//glfwSetWindowFocusCallback(window->ptr_window, inputLogicSystemType::windowFocusCallback);

		/*****************************/

		currentContext.init();
		#ifdef ENABLE_EDITOR
				currentContext.getSceneContext().setState(testSceneStateType::kStop);
				std::cout << "Editor Mode" << std::endl;
		#else
				currentContext.getSceneContext().setState(testSceneStateType::kPlay);
				currentContext.getEditorContext().reloadScript = true;
				
		#endif
		//================ FONT RENDERING ================//
		RenderBatch::Init();
		FontRenderer::Init();


		if (!FontRenderer::LoadFont(fontPath, fontSize, 27)) {}
		//================ FONT RENDERING ================//


		sceneManager.loadScene("Main_Menu");
		//sceneManager.loadScene("Game_Libra_01");
		currentContext.getEditorContext().reloadScript = true;

		running = true;
		return kOk;
	}



	void engineType::run() {



		glfwMakeContextCurrent(window->ptr_window);
		glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);
		


		/* -------------------------------------------start of audio FMOD code -------------------------------------------*/


		//std::string audioFilePath = "../Extern/Assets/Mini-Level-Starting-Breath_1.wav";



		/*------------------------------------------- end of audio FMOD code ------------------------------------*/


		/* -------------------------------------------start of scene manager code -------------------------------------------*/

		//TEMPORARY FOR PRTOTOTYPE
		if (InputHandler::playTransitionAudio == true) {
			systemManager.playAudio("03.Gift_Linear");
			InputHandler::playTransitionAudio = false;
		}


		if (InputHandler::faded == true) {
			sceneManager.changeScene("Game_Libra_01");
			InputHandler::faded = false;
		}
		/*------------------------------------------- end of scene manager code ------------------------------------*/


		// Query the framebuffer size
		GLint viewport[4];
		glGetIntegerv(GL_VIEWPORT, viewport);
		
#ifdef ENABLE_EDITOR

		InputHandler::isMouseInScreen(screenPos, availableSize); // Update scene mouse position
#else
		InputHandler::isMouseInScreen(window->ptr_window); // Update scene mouse position
#endif

		// Render the texture at the framebuffer's size



		// Check if mouse is in the screen, print the x and y coordinates
		
		// Check if mouse is in the screen, print the x and y coordinates

		//
		if (InputHandler::isEntityDragging) {
			InputHandler::getScenePosition(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
			InputHandler::mouseDragOffset = Vector2DType(static_cast<float>(InputHandler::mouseDragPressPosx - InputHandler::mousePrevPos.x), static_cast<float>(InputHandler::mouseDragPressPosy - (InputHandler::mousePrevPos.y)));
			//std::cout << "\nPress x: " << InputHandler::mouseDragPressPosx << ", Press y: " << InputHandler::mouseDragPressPosy;
			//std::cout << "\nOffset x: " << InputHandler::mouseDragOffset.x << ", Offset y: " << InputHandler::mouseDragOffset.y;
			InputHandler::mouseDragOffset = { 0.0, 0.0 };
		}

		//=========================================TEMPORARY TESTING FOR COLLISION=======================================================
		positionComponentType selectedPos{};
		if (componentFactory.entityIsValid(selectedEntity)) {
			selectedPos = componentFactory.getComponentData<positionComponentType>(selectedEntity);
		}
		else {
			selectedPos.pos = { 5000.f,5000.f };
		}
		for (auto i : entitiesArr) {
			if (i == selectedEntity) {
				continue;
			}
			boxCollider2DComponentType gridColliBox = componentFactory.getComponentData<boxCollider2DComponentType>(i);
			if (gridColliBox.isGrid) {
				positionComponentType gridPos = componentFactory.getComponentData<positionComponentType>(i);
				if (physicsSystem::isTileInGrid(Vector2DType{ selectedPos.pos.x,selectedPos.pos.y },
					Vector2DType{ gridPos.pos.x ,gridPos.pos.y }, gridColliBox.width, gridColliBox.height)) {
					componentFactory.setComponent<positionComponentType>(selectedEntity, gridPos);
					
				}
			}
		}
		//=========================================TEMPORARY TESTING FOR COLLISION=======================================================

		
		assetsManager.getFMODSystem();

		
		signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		
		glfwPollEvents();

		systemManager.update();
	

		
		if (currentContext.getEditorContext().reloadIndex == true) {
			selectedEntity = NO_ENTITY;
			currentContext.getEditorContext().reloadIndex = false;
		}

	

		/* Swap front and back buffers */
		glfwSwapBuffers(window->ptr_window);
		/****** Render End*******/

		/* Poll for and process events */
		eventManager.dispatchEvent();
		//GLint w{ GLHelper::width }, h{ GLHelper::height };
		////static GLint old_w{}, old_h{};
		////// update viewport settings in vps only if window's dimension change
		////if (w != old_w || h != old_h) {
		////	
		////	old_w = w;
		////	old_h = h;
		////}

		//Check for whether engine continue
		if (glfwWindowShouldClose(window->ptr_window)) {
			quit();
		}

		return;
	}

	void engineType::unload() {
		RenderBatch::Shutdown();
		systemManager.terminate();
		scriptEngineType::getInstance().terminate();
		assetsManager.terminate();
		componentFactory.terminate();
		glfwDestroyWindow(window->ptr_window);
		window->cleanup();
		FontRenderer::Exit();

	}

	void engineType::quit() {
		running = false;
	}

	bool engineType::engineRunning() {
		return running;
	}


	void FPSControlType::start() {
		startTime = glfwGetTime();
		return;
	}

	void FPSControlType::end() {
		endTime = glfwGetTime();
		elapsedTime = endTime - startTime;
		//if (elapsedTime < targetFrameTime) {
		//	double sleepTime = (targetFrameTime - elapsedTime) / 2;
		//	std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
		//}
		elapsedTime = glfwGetTime() - startTime;
		totalElapsedTime += elapsedTime;
		++frameCount;
		if (totalElapsedTime > 1.0) {
			FPS = frameCount / totalElapsedTime;
			frameCount = 0;
			totalElapsedTime = 0;
		}
	}

	double FPSControlType::getElapsedTime() {
		return glfwGetTime() - startTime;
	}

	double FPSControlType::getCurrentTime() {
		return glfwGetTime();
	}
	
	double FPSControlType::getFPS() {
		return FPS;
	}
}
