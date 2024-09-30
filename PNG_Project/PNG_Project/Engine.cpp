#include "Engine.h"
#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "GuiFile.h"
#include "HUDSystem.h"
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "Matrix3x3.h"
#include "Drawing.h"


int r = 255;
int g = 0;
int blue = 0;
namespace png {

	float bg[3];

	engineStateType engineType::init() {
		/*Window init*/
		//throw('s');

		/*if (!glfwInit()) return kError;
		window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
		if (!window)
		{
			glfwTerminate();
			return kError;
		}*/
		///*************/
		///* ImGui Init */
		//ImGui::CreateContext();
		//IMGUI_CHECKVERSION();
		//ImGui::StyleColorsDark();
		//ImGui_ImplOpenGL2_Init();
		//ImGui_ImplGlfw_InitForOpenGL(window, true);
		///*************/
		

		GLHelper::init(1640, 980, "try");
		//std::cout << glGetString(GL_VERSION);

		glfwMakeContextCurrent(window->ptr_window);
		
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
		ImGui_ImplGlfw_InitForOpenGL(window->ptr_window, true);
		//ImGui_ImplOpenGL2_Init();
		ImGui_ImplOpenGL3_Init("#version 450");

		/* Create object for math matrix and testing */
		Matrix3x3 matrix3x3;
		matrix3x3.TestMyMath();

		gui::init(window->ptr_window);

		
		/*************/

		componentFactory.factoryInit();
		running = true;

		return kOk;
	}
	
	void engineType::run() {

		glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();*/
		
		gui::begin();
		//ImGui::DockSpaceOverViewport( 1, ImGui::GetMainViewport());// , ImGuiDockNodeFlags_PassthruCentralNode);

		//temp
		// update physics system
		physicSys.update();

		//////////////////////////////////////////////////
		//glClear(GL_COLOR_BUFFER_BIT);

		std::string str = "some debugging outputw348279ihsdfkjh";
		/////////////////Test////////////////////
		entityType a{};
		entityType b{};
		//Test add entity
		//a = componentFactory.addEntity();
		//b = componentFactory.deserializeEntity();
		//b = componentFactory.addEntity();
		pngDebug::output(str, r, g, blue);
		gui::end();

		/*
		///Sample Code to use pngDebug::output();
		std::string ssdf{ "Component amount after add:" };
		ssdf += std::to_string(componentFactory.getEntityCount());
		ssdf += "\n";
		pngDebug::output(ssdf);
		/////////////////////////////////////////////////////////
		*/

		a = componentFactory.cloneEntity(b);
		//std::cout << "Component amount after clone:" << componentFactory.getEntityCount() << std::endl;
		//Test add and access component
		//componentFactory.setComponent<test1Type>(a, { 10,20 });
		//componentFactory.setComponent<test1Type>(b, { 7,25 });
		/*std::vector<int> testVec{ 3,4 };
		test2Type test{ testVec };
		componentFactory.setComponent<test2Type>(b, test);*/
		//test1Type output = componentFactory.getComponentData<test1Type>(a);
		//std::cout << "a has data " << output.x << ", " << output.y << std::endl;
		test1Type output = componentFactory.getComponentData<test1Type>(b);
		test2Type output2 = componentFactory.getComponentData<test2Type>(b);
		//std::cout << "b has data " << output.x << ", " << output.y << " and ";
		for (std::size_t i{}; i < output2.abc.size(); ++i) {
			std::cout << output2.abc[i] << ",";
		}
		output = componentFactory.getComponentData<test1Type>(a);
		output2 = componentFactory.getComponentData<test2Type>(a);
		//std::cout << "a has data " << output.x << ", " << output.y << " and ";
		for (std::size_t i{}; i < output2.abc.size(); ++i) {
			std::cout << output2.abc[i] << ",";
		}

		componentFactory.serializeEntity(a);
		//componentFactory.serializeEntity(b);

		//quit();

		
		
		//pngDebug::output("System Shutting Down");


		//ImGui::Begin("ImGui Debugging Window2");
		//ImGui::End();

		//ImGui::Render

		/******** Render here *******/
		Renderer::DrawSquare(Vec2{ -1.0, 1.0f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		Renderer::DrawCircle(Vec2{ 0.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		/* Random ImGui code here -
		To create a new window and output text
		//Will test out shifting this part to Debug
		*/
/*
		volumeComponentType volume{ 0.5 };
		HUDSystem* hudSys = new HUDSystem();
		hudSys->RenderUI(volume);

		*/
		


		/*ImGui::Begin("ImGui Debugging Window");
		ImGui::Text("Any Debugging Output");
		ImGui::End();*/


		// ImGui::Begin("Test");

		// ImGui::ColorPicker3("Background Color", bg);

		// ImGui::End();


		// ImGui::Render();

		//ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		/* End of Random ImGui code chunk*/
		/* Random Call debug code here;
		*/
		pngDebug::testAssert();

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
		//glfwTerminate();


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


	void engineSystem::update() {

	}
}
