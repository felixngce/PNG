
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
#include <iostream>
#include <chrono>
#include <algorithm>

#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "fmod.hpp"
#include "fmod_studio.hpp"
#include "fmod_errors.h"

#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "GuiFile.h"
#include "NewInputHandler.h"
#include "HUDSystem.h"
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
#include "DragAndDrop.h"
#include "Xbox.h"


namespace png {
	Camera engineType::camera{0.f,0.f, glm::vec3(0.0f,0.0f,10.0f) };

	engineStateType engineType::init() {
		////test output is here
		///* Create object for math vector3d testing */
		//Vector3DType vector3d;
		//VectorTests += vector3d.vector3dTestCases();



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
		glfwSetWindowFocusCallback(window->ptr_window, HUDSystem::focusCallBack);
		//gui::init(window->ptr_window);
#ifdef ENABLE_EDITOR
		levelEditor.initialize(window->ptr_window);
#endif
		GLHelper::windowStatus = window->ptr_window;
		//GLHelper::toggleFullscreen(window->ptr_window);
		
		//glfwSetWindowFocusCallback(window->ptr_window, inputLogicSystemType::windowFocusCallback);

		DragAndDrop::init(window->ptr_window);
		/*****************************/

		currentContext.init();
		#ifdef ENABLE_EDITOR
				currentContext.getSceneContext().setState(testSceneStateType::kStop);
				std::cout << "Editor Mode" << std::endl;
		#else
				currentContext.getSceneContext().setState(testSceneStateType::kPlay);
				currentContext.getEditorContext().reloadScript = true;
				std::cout << "Game Runtime Mode" << std::endl;
		#endif
		//================ FONT RENDERING ================//
		RenderBatch::Init();
		FontRenderer::Init();

		//================ FONT RENDERING ================//


		sceneManager.activateChangeScene("Splash_Screen");
		//sceneManager.loadScene("Game_Libra_01");
		currentContext.getEditorContext().reloadScript = true;

		running = true;
		return kOk;
	}

	int countFilesInPath(const std::filesystem::path& directoryPath) {
		int fileCount = 0;

		// Check if the directory exists
		if (std::filesystem::exists(directoryPath) && std::filesystem::is_directory(directoryPath)) {
			for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
				if (entry.is_regular_file()) {
					++fileCount;
				}
			}
		}
		else {
			std::cerr << "Invalid directory path: " << directoryPath << std::endl;
		}

		return fileCount;
	}

	void engineType::run() {
		currentContext.update();
		levelEditor.Update(window->ptr_window, camera);
		//camera = { static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height), glm::vec3(0.0f,0.0f,10.0f) };
		//setOrthographicSize(GLHelper::height/2.f);
		glfwPollEvents();
		PollControllerAndMoveMouse();

		systemManager.update();
		sceneManager.update();

#ifdef ENABLE_EDITOR
		//levelEditor.Update(window->ptr_window, camera);
		gui::end();

		gui::render();
#else

#endif
		
		//ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	
		/* Swap front and back buffers */
		glfwSwapBuffers(window->ptr_window);
		/****** Render End*******/

		/* Poll for and process events */
		eventManager.dispatchEvent();

		//Check for whether engine continue
		if (glfwWindowShouldClose(window->ptr_window) || currentContext.getInstance().getWindowContext().isQuiting()) {
			quit();
		}

		return;
	}

	void engineType::unload() {
		RenderBatch::Shutdown();

#ifdef ENABLE_EDITOR
		//levelEditor.Update(window->ptr_window, camera);
		gui::unload();

#else

#endif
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


	//void FPSControlType::start() {
	//	startTime = glfwGetTime();
	//	return;
	//}

	//void FPSControlType::end() {
	//	endTime = glfwGetTime();
	//	elapsedTime = endTime - startTime;
	//	//if (elapsedTime < targetFrameTime) {
	//	//	double sleepTime = (targetFrameTime - elapsedTime) / 2;
	//	//	std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
	//	//}
	//	elapsedTime = glfwGetTime() - startTime;
	//	totalElapsedTime += elapsedTime;
	//	++frameCount;
	//	if (totalElapsedTime > 1.0) {
	//		FPS = frameCount / totalElapsedTime;
	//		frameCount = 0;
	//		totalElapsedTime = 0;
	//	}
	//}

	//double FPSControlType::getElapsedTime() {
	//	return glfwGetTime() - startTime;
	//}

	//double FPSControlType::getCurrentTime() {
	//	return glfwGetTime();
	//}
	//
	//double FPSControlType::getFPS() {
	//	return FPS;
	//}
}
