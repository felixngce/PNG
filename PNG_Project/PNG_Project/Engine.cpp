#include "Engine.h"
#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "HUDSystem.h"
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl2.h"

#include "Matrix3x3.h"
#include "Drawing.h"


namespace png {
	engineStateType engineType::init() {
		/*Window init*/
		GLHelper::init(1640, 980, "try");

		
		Renderer::Init();

		/*************/

		/* ImGui Init */
		ImGui::CreateContext();
		IMGUI_CHECKVERSION();
		ImGui::StyleColorsDark();
		ImGui_ImplOpenGL2_Init();
		ImGui_ImplGlfw_InitForOpenGL(window->ptr_window, true);
		/*************/

		/* Create object for math matrix and testing */
		Matrix3x3 matrix3x3;
		matrix3x3.TestMyMath();

		
		componentFactory.factoryInit();
		running = true;

		return kOk;
	}
	
	void engineType::run() {

		// update physics system
		physicSys.update();

		

		/////////////////Test////////////////////
		entityType a{};
		entityType b{};
		//Test add entity
		//a = componentFactory.addEntity();
		//b = componentFactory.deserializeEntity();
		//b = componentFactory.addEntity();
		//std::cout << "Component amount after add:" << componentFactory.getEntityCount() << std::endl;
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
		glClearColor(0.7f, 0.7f, 0.f, 1.f);
		glClear(GL_COLOR_BUFFER_BIT);

		Renderer::DrawSquare(Vec2{ -1.0, 1.0f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		Renderer::DrawCircle(Vec2{ 0.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);

		/* Random ImGui code here -
		To create a new window and output text
		//Will test out shifting this part to Debug
		*/
		ImGui_ImplOpenGL2_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		//temp
		volumeComponentType volume{ 0.5 };
		HUDSystem* hudSys = new HUDSystem();
		hudSys->RenderUI(volume);

		ImGui::Begin("ImGui Debugging Window");
		ImGui::Text("Any Debugging Output");

		ImGui::End();

		ImGui::Render();
		ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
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
		ImGui_ImplOpenGL2_Shutdown();
		ImGui_ImplGlfw_Shutdown();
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
