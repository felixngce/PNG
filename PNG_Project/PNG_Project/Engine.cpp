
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

#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "GuiFile.h"
#include "InputHandler.h"
#include "HUDSystem.h"
#include "Assets.h"
#include "System.h"
#include <limits>
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "Vector3D.h"
#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "Maths.h"
#include "Rendering.h"
#include "Physics.h"



namespace png {

	const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	float bg[3];
	//entityType engineType::selectedEntity = -1;
	bool engineType::setBackground = false;
	bool engineType::setDrawDebug = false;
	entityType engineType::selectedEntity = SIZE_MAX;

	//Temp For M1
	int r = 255;
	int g = 0;
	int blue = 255;
	std::string MatrixTests;
	std::string VectorTests;
	static int frameCount = 0;
	static double totalDeltaTime = 0;
	static double FPS = 0;
	static double totalElapsed = 0;

	engineStateType engineType::init() {
		/*Window init*/

		GLHelper::init();
		//std::cout << glGetString(GL_VERSION);


		//Renderer::Init();
		/*************/


		/*String for ImGui*/
		std::string initOutput = "";
		/**********************/
		
		// Create an InputHandler instance with the window
		//InputHandler inputHandler(window->ptr_window);
		/*************/
		/* Create object for math matrix and testing */

		// matrix3x3
		Matrix3x3 matrix3x3;
		matrix3x3.TestMyMath();		
		MatrixTests = matrix3x3.TestMyMath();

		// matrix4x4
		Matrix4x4 matrix4x4;
		MatrixTests += matrix4x4.TestMat4x4();
		//MatrixTests += matrix4x4.TestMyMath();

		/* Create object for math vector2d testing */
		Vector2DType vector2d;
		VectorTests = vector2d.vector2dTestCases();

		/* Create object for math vector3d testing */
		Vector3DType vector3d;
		VectorTests += vector3d.vector3dTestCases();
		

		//test output is here
		/*******Component Factory Init******/
		componentFactory.factoryInit();

		assetsManager.init();
		systemManager.init(componentFactory, assetsManager);
		InputHandler::getInstance().init(window->ptr_window);

		/*************/
		/*gui::end();
		gui::render();
		gui::unload();*/
		// ImGui Initalisation For The Buttons. This should always be as late as possible
		gui::init(window->ptr_window);
		/**********************/

		
		

		// Create an InputHandler instance with the window
		//InputHandler inputHandler(window->ptr_window);

		running = true;
		/*************/

		return kOk;
	}

	void engineType::run() {
	
		glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);

		
		gui::load();
		gui::begin("Matrix Tests (Temporary)");

		pngDebug::output(MatrixTests, 0, 0, 255);
		gui::end();

		//ImGui Start, all codes and system calls should be between this and 
		// the gui::end to output to the gui debugging window
		gui::begin("Debugging Window");
		//Possible code to use/ Reference. 
		//ImGui::DockSpaceOverViewport( 1, ImGui::GetMainViewport());// , ImGuiDockNodeFlags_PassthruCentralNode);

	

		///Sample Code/ How to use pngDebug::output();
		/* Ensure that you have debugging.h and that this call is made in between the gui::begin and gui::end */ 
		/*
		componentFactory.addEntity();
		std::string ssdf{"Component amount after add:"};
		ssdf += std::to_string(componentFactory.getEntityCount());
		ssdf += "\n";
		pngDebug::output(ssdf, r, g, blue);
		*/
		/////////////////////////// FPS //////////////////////////////
		png::FPSControlType& fpsControl = FPSControlType::getInstance();
		double currentFPS = fpsControl.getFPS();
		
		std::string fps{ "Average FPS: " };

		fps += "%d fps\n";
		pngDebug::output(fps, currentFPS, 255, 255, 255);
		
		std::string str = "Debugging output: ";
	
		pngDebug::EntityDetails& ent = pngDebug::EntityDetails::getOutput();

		//test output is here
		pngDebug::checkThisForMe(ent.getStrings().size(), false, 0);

		for (std::string s : ent.getStrings()) {
			str += s;
		}
		
		pngDebug::output(str, 0, 255, 255);
		str = "";

		pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
	

		for (std::string s : debug.getStrings()) {
			str += "\n";
			str += s;
			//str += "\n";
		}

		


		pngDebug::output(str, r, 100, 0);
		/////////////////////////// FPS DEBUG END //////////////////////////////
		totalDeltaTime += fpsControl.getCurrentTime();
			/* ImGui Mouse Cursor Output Delete */
		if (debug.getStrings().size() > 10 && totalDeltaTime > debug.timeToClear) {
			debug.deleteOutput(0);
			totalElapsed = 0;
		}

		/******** Render here *******/
		// white square
		//Renderer::DrawSquare(Vector2DType{ 3.0, 1.5f }, 0.0f, Vector2DType{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		// red circle
		//Renderer::DrawCircle(Vector2DType{ 3.0f, 0.0f }, Vector2DType{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		// update physics system
		png::physicsSystem phySystemInstance(componentFactory);
		signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		//signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		phySystemInstance.update(componentFactory.getEntitiesWithSignature(renderSignature));



		/******** Render here *******/
		//Renderer::DrawSquare(Vector2DType{ -1.0, 1.0f }, 0.0f, Vector2DType{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		//Renderer::DrawCircle(Vector2DType{ 0.0f, 0.0f }, Vector2DType{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);
		systemManager.update();

		//Render

		if (glfwWindowShouldClose(window->ptr_window)) {
			pngDebug::output("System Shutting Down");
		}
		gui::end();
		gui::begin("Background");
		ImGui::ColorPicker3("Pick Color", bg);

		std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);
		ImGui::Checkbox("Render Background", &setBackground);
		ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);

		if (ImGui::Button("Add Game Object")) {
			if (selectedEntity != SIZE_MAX) {
				entityType newEntityID = componentFactory.cloneEntity(selectedEntity);

				float posX = getRandomFloat(-0.95f, 0.95f);
				float posY = getRandomFloat(-0.95f, 0.95f);

				Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
				positionComponentType pos{ posVec };
				componentFactory.setComponent<positionComponentType>(newEntityID, pos);
			}
			else {
				componentFactory.addSquareEntity();
			}
			
			debug.addOutput("Add game object");
			//pngDebug::output("Add game object");
		}
		if (ImGui::Button("Delete Game Object")) {
			// Delete the selected game object
			if (selectedEntity != SIZE_MAX) {
				componentFactory.removeEntity(selectedEntity);
				auto it = std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity);
				if (it != entitiesArr.end()) {
					_int64 index = std::distance(entitiesArr.begin(), it);
					if (index < static_cast<_int64>(entitiesArr.size()) - 1)
						selectedEntity = entitiesArr[index + 1];
					else if (index > 0) {
						selectedEntity = entitiesArr[index - 1];
					}
					else {
						selectedEntity = SIZE_MAX;
					}

					entitiesArr.erase(it);
					debug.addOutput("Delete game object");

				}

			}
			debug.addOutput("Game object not found");


		}

		static int currItemIndex = -1;
		std::string objectName = "GameObject";
		// Create the ImGui Combo dropdown list
		if (ImGui::BeginCombo(" ", (currItemIndex >= 0) && (entitiesArr.size()) ? (objectName + std::to_string(selectedEntity)).c_str() : "Select Obj")) {
			for (int i = 0; i < entitiesArr.size(); i++) {
				bool isSelected = (currItemIndex == i);
				if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
					currItemIndex = i;  // Update the selected item
					selectedEntity = entitiesArr[i];  // Save the selected item
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
			}
			ImGui::EndCombo();
		}

		gui::end();
		gui::render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		/* End of ImGui code chunk*/
	

		/* Swap front and back buffers */
		glfwSwapBuffers(window->ptr_window);
		/****** Render End*******/

		/* Poll for and process events */
		glfwPollEvents();

		//Check for whether engine continue
		if (glfwWindowShouldClose(window->ptr_window)) {
			/*gui::begin("Debug Console");
			pngDebug::output("System Shutting Down"); 
			gui::end();
			gui::render();*/
			quit();
		}

		return;
	}

	void engineType::unload() {

		/* Random ImGui code chunk 2 -
		To close the instance */

		gui::unload();
		glfwDestroyWindow(window->ptr_window);

		//Renderer::Shutdown();
		glfwTerminate();

		systemManager.terminate();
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
		if (elapsedTime < targetFrameTime) {
			double sleepTime = (targetFrameTime - elapsedTime) / 2;
			std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
		}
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
