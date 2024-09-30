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

#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "Drawing.h"
#include "Physics.h"


int r = 255;
int g = 0;
int blue = 255;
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

		// Create an InputHandler instance with the window
		InputHandler inputHandler(window->ptr_window);
		/*************/

		// ImGui Initalisation. This should always be as late as possible
		gui::init(window->ptr_window);
		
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

		//ImGui Start, all codes and system calls should be between this and 
		// the gui::end to output to the gui debugging window
		gui::begin("Debugging Window");
		//Possible code to use/ Reference. 
		//ImGui::DockSpaceOverViewport( 1, ImGui::GetMainViewport());// , ImGuiDockNodeFlags_PassthruCentralNode);

		std::string str = "some debugging output";
		pngDebug::output(str, r, g, blue); 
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
		componentFactory.addEntity();
		std::string ssdf{ "Average FPS: " };
		ssdf += std::to_string(1/fpsControl.getElapsedTime());
		ssdf += " hertz\n";
		pngDebug::output(ssdf, 255, 255, 255);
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
		////std::cout << "Component amount after add:" << componentFactory.getEntityCount() << std::endl;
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


		//////////////////////////////////////////////////
		

		/******** Render here *******/
		// white square
		Renderer::DrawSquare(Vec2{ 3.0, 1.5f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		// red circle
		Renderer::DrawCircle(Vec2{ 3.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		// update physics system
		png::physicsSystem phySystemInstance;
		phySystemInstance.update();

		testPhysics();


		/* Random ImGui code here -
		To create a new window and output text
		//Will test out shifting this part to Debug
		*/
/*
		volumeComponentType volume{ 0.5 };
		HUDSystem* hudSys = new HUDSystem();
		hudSys->RenderUI(volume);

		*/
		


		gui::end();

		gui::begin("Background");
		ImGui::ColorPicker3("Pick Color", bg);
		gui::end();

		gui::render();

		/* End of Random ImGui code chunk*/
		/* Random Call debug code here;
		*/
		pngDebug::testAssert();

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
		std::cout << "System Shutting Down" << std::endl;
		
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
