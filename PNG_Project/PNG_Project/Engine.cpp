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
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "Vector3D.h"
#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "Drawing.h"
#include "Physics.h"

//Temp For M1
int r = 255;
int g = 0;
int blue = 255;
std::string MatrixTests;
static int frameCount = 0;
static double totalDeltaTime = 0;
static double FPS = 0;
static double totalElapsed = 0;

namespace png {

	float bg[3];

	engineStateType engineType::init() {
		/*Window init*/
		GLHelper::init(1640, 980, "try");
		glfwMakeContextCurrent(window->ptr_window);
		Renderer::Init();
		/*************/

		/* Create object for math matrix and testing */
		// matrix3x3
		Matrix3x3 matrix3x3;
		matrix3x3.TestMyMath();

		// matrix4x4
		Matrix4x4 matrix4x4;
		matrix4x4.TestMat4x4();
		/*************/

		/*String for ImGui*/
		std::string initOutput = "";
		/**********************/
		
		// Create an InputHandler instance with the window
		InputHandler inputHandler(window->ptr_window);
		/*************/
		/* Create object for math matrix and testing */
		//Matrix3x3 matrix3x3;
		//matrix3x3.TestMyMath();		
		MatrixTests = matrix3x3.TestMyMath();

		/* Create object for math vector2d testing */
		Vector2DType vector2d;
		vector2d.vector2dTestCases();

		/* Create object for math vector3d testing */
		Vector3DType vector3d;
		vector3d.vector3dTestCases();

		/*************/
		/*gui::end();
		gui::render();
		gui::unload();*/
		// ImGui Initalisation For The Buttons. This should always be as late as possible
		gui::init(window->ptr_window);
		/**********************/

		
		/*******Component Factory Init******/
		componentFactory.factoryInit();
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
		png::FPSControlType& fpsControl = FPSControlType::getInstance();
		double deltaTime = fpsControl.getElapsedTime(); 
		
		totalElapsed += deltaTime; //Counter to clear the cmd
		totalDeltaTime += deltaTime; //Counter for FPS. Time is reset everytime after 0.01

		std::string fps{ "Average FPS: " };
		frameCount++;

		if (totalDeltaTime > 0.01) {
			FPS = frameCount / totalDeltaTime;
			totalDeltaTime = 0;
			frameCount = 0;
		}

		fps += std::to_string(FPS);
		fps += " fps\n";
		pngDebug::output(fps, 255, 255, 255);

		std::string str = "Debugging output: ";
		pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

		for (std::string s : debug.getStrings()) {
			str += "\n";
			str += s;
			//str += "\n";
		}
		pngDebug::output(str, r, 100, 0);

		/////////////////Test////////////////////
		/*entityType a{};
		entityType b{};*/
		//Test add entity
		//a = componentFactory.addEntity();
		//b = componentFactory.deserializeEntity();
		//b = componentFactory.addEntity();
	
		/////////////////////////////////////////////////////////
		
		//a = componentFactory.cloneEntity(b);
		//b = componentFactory.addEntity();
		////
		// 
		//  << "Component amount after add:" << componentFactory.getEntityCount() << std::endl;
		////a = componentFactory.cloneEntity(b);
		////std::cout << "Component amount after clone:" << componentFactory.getEntityCount() << std::endl;
		////Test add and access component
		////componentFactory.setComponent<test1Type>(a, { 10,20 });
		//componentFactory.setComponent<test1Type>(b, { 7,25 });
		//std::vector<int> testVec{ 3,4 };
		//test2Type test{ testVec };
		//componentFactory.setComponent<test2Type>(b, test);
		////test1Type output = componentFactory.getComponentData<test1Type>(a);
		////std::cout << "a has data " << output.x << ", " << output.y << std::endl;
		//test1Type output = componentFactory.getComponentData<test1Type>(b);
		//test2Type output2 = componentFactory.getComponentData<test2Type>(b);
		//std::cout << "b has data " << output.x << ", " << output.y << " and ";
		//for (std::size_t i{}; i < output2.abc.size(); ++i) {
		//	std::cout << output2.abc[i] << ",";
		//}
		//componentFactory.removeEntity(b);
		//output = componentFactory.getComponentData<test1Type>(b);
		//output2 = componentFactory.getComponentData<test2Type>(b);
		////std::cout << "a has data " << output.x << ", " << output.y << " and ";
		//for (std::size_t i{}; i < output2.abc.size(); ++i) {
		//	std::cout << output2.abc[i] << ",";
		//}

		//componentFactory.serializeEntity(a);
		//componentFactory.serializeEntity(b);

		//quit();

		//quit();


		//////////////////////////////////////////////////
		

		/******** Render here *******/
		// white square
		Renderer::DrawSquare(Vec2{ 3.0, 1.5f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		// red circle
		Renderer::DrawCircle(Vec2{ 3.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		// update physics system
		png::physicsSystem phySystemInstance;
		phySystemInstance.update();



		/* Random ImGui code here -
		To create a new window and output text
		//Will test out shifting this part to Debug
		*/
/*
		volumeComponentType volume{ 0.5 };
		HUDSystem* hudSys = new HUDSystem();
		hudSys->RenderUI(volume);

		*/
		

		if (glfwWindowShouldClose(window->ptr_window)) {
			pngDebug::output("System Shutting Down");
		}
		gui::end();
		gui::begin("Background");
		ImGui::ColorPicker3("Pick Color", bg);
		gui::end();
		gui::render();

		/* End of Random ImGui code chunk*/
		/* Random Call debug code here;
		*/
		
		pngDebug::testAssert();
		if (debug.getStrings().size() != 0 && totalElapsed > debug.timeToClear) {
			debug.deleteOutput(0);
			totalElapsed = 0;
		}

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
		//glfwTerminate();
		//std::cout << "System Shutting Down" << std::endl;
		
		Renderer::Shutdown();
		glfwTerminate();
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
			double sleepTime = targetFrameTime - elapsedTime;
			std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
		}
	}

	double FPSControlType::getElapsedTime() {
		endTime = glfwGetTime();
		return endTime - startTime;
	}

	double FPSControlType::getCurrentTime() {
		return glfwGetTime();
	}


	

}
