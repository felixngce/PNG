#include "Engine.h"

#include <thread>
#include <chrono>

#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "InputHandler.h"
#include "HUDSystem.h"
#include "Assets.h"
#include "System.h"
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "Matrix3x3.h"
#include "Drawing.h"
#include "Rendering.h"


namespace png {

	float bg[3];

	engineStateType engineType::init() {
		/*Window init*/

		GLHelper::init();
		//std::cout << glGetString(GL_VERSION);

		
		Renderer::Init();

		/*************/

		/* ImGui Init */
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		ImGui::StyleColorsDark();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		io.FontGlobalScale = 2.0f;

		std::cout << "ENGINE CPP : \n" << GLHelper::ptr_window << std::endl;
		ImGui_ImplGlfw_InitForOpenGL(window->ptr_window, false);
		//ImGui_ImplOpenGL2_Init();
		ImGui_ImplOpenGL3_Init("#version 450");

		/* Create object for math matrix and testing */
		Matrix3x3 matrix3x3;
		matrix3x3.TestMyMath();

		

		
		componentFactory.factoryInit();
		assetsManager.init();
		systemManager.init(componentFactory, assetsManager);
		InputHandler::getInstance().init(window->ptr_window);

		// Create an InputHandler instance with the window
		//InputHandler inputHandler(window->ptr_window);

		running = true;

		return kOk;
	}
	
	void engineType::run() {

		glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		//ImGui::DockSpaceOverViewport( 1, ImGui::GetMainViewport());// , ImGuiDockNodeFlags_PassthruCentralNode);

		//temp
		// update physics system
		//physicSys.update();

		

		/////////////////Test////////////////////
		entityType a{};
		entityType b{};

		//Test add entity
		a = componentFactory.deserializeEntity();
		b = componentFactory.cloneEntity(a);
		a = componentFactory.addEntity();
		componentFactory.setComponent<xformMatrixComponentType>(a, { {1.1,2.2}, {3.3,4.4}, 5.6 });
		

		componentFactory.serializeEntity(b);

		quit();

		//////////////////////////////////////////////////

		//ImGui::Begin("ImGui Debugging Window");
		//ImGui::Text("After Remove entity: \n");
		//ImGui::Text("a has data: \n");
		//ImGui::Text((std::to_string(output.x)).c_str());
		//ImGui::Text(",");
		//ImGui::Text((std::to_string(output.y)).c_str());
		//ImGui::Text("\nComponent amount after delete: ");
		//ImGui::Text((std::to_string(componentFactory.getEntityCount())).c_str());
		//ImGui::End();

		//ImGui::Render

		/******** Render here *******/
		Renderer::DrawSquare(Vec2{ -1.0, 1.0f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		Renderer::DrawCircle(Vec2{ 0.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		//systemManagerType::getInstance().update();
		//Render

		/* Random ImGui code here -
		To create a new window and output text
		//Will test out shifting this part to Debug
		*/
/*
		volumeComponentType volume{ 0.5 };
		HUDSystem* hudSys = new HUDSystem();
		hudSys->RenderUI(volume);

		*/
		


		ImGui::Begin("ImGui Debugging Window");
		ImGui::Text("Any Debugging Output");



		///////////////////////////////////////////////////////////////////

			// Update the input states
		
		


		//std::cout << "\nMouse position: (" << mouseX << ", " << mouseY << ")" << std::endl;



		//////////////////////////////////////////////////////////////////
		ImGui::End();


		ImGui::Begin("Test");

		ImGui::ColorPicker3("Background Color", bg);

		ImGui::End();


		ImGui::Render();

		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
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
			quit();
		}

		return;
	}

	void engineType::unload() {
		/* Random ImGui code chunk 2 -
		To close the instance */
		//ImGui_ImplOpenGL2_Shutdown();


		glfwDestroyWindow(window->ptr_window);
		glfwTerminate();


		ImGui_ImplGlfw_Shutdown();
		ImGui_ImplOpenGL3_Shutdown();

		ImGui::DestroyContext();
		/* End of Random ImGui code chunk 2 */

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
