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
#include <limits>
//temp
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include "Matrix3x3.h"
#include "Drawing.h"
#include "Rendering.h"


namespace png {

	const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	float bg[3];
	entityType engineType::selectedEntity = -1;
	bool engineType::setBackground = false;
	engineStateType engineType::init() {
		/*Window init*/

		GLHelper::init(1640, 980, "try");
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
		assetsManagerType::getInstance().init();
		systemManagerType::getInstance().init(componentFactory);
		//systemManager.init(componentFactory);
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


		////Test add entity
		//a = componentFactory.addEntity();
		//////b = componentFactory.deserializeEntity();
		////b = componentFactory.addEntity();
		//std::cout << "Component amount after add:" << componentFactory.getEntityCount() << std::endl;
		//a = componentFactory.cloneEntity(b);
		//std::cout << "Component amount after clone:" << componentFactory.getEntityCount() << std::endl;
		////Test add and access component
		//componentFactory.setComponent<volumeComponentType>(a, {10.5});
		/////*std::vector<int> testVec{ 3,4 };
		////test2Type test{ testVec };
		////componentFactory.setComponent<test2Type>(b, test);
		////*/
		////std::vector<int> testVec{ 3,4 };
		////test2Type test{ testVec };
		////componentFactory.setComponent<test2Type>(b, test);

		//volumeComponentType volOutout = componentFactory.getComponentData<volumeComponentType>(a);
		//std::cout << "a has data " << volOutout.volume << ", " << volOutout.volume << std::endl;
		//std::cout << "a has signature " << componentFactory.getSignature(a) << std::endl;

		//componentFactory.removeComponent<volumeComponentType>(a);
		//volOutout = componentFactory.getComponentData<volumeComponentType>(a);
		//std::cout << "a has data after removal" << volOutout.volume << ", " << volOutout.volume << std::endl;
		//std::cout << "a has signature after removal " << componentFactory.getSignature(a) << std::endl;

		//componentFactory.removeEntity(a);
		//std::cout << "Component amount after delete:" << componentFactory.getEntityCount() << std::endl;
		//test1Type output = componentFactory.getComponentData<test1Type>(b);
		//test2Type output2 = componentFactory.getComponentData<test2Type>(b);
		////std::cout << "b has data " << output.x << ", " << output.y << " and ";
		//for (std::size_t i{}; i < output2.abc.size(); ++i) {
		//	std::cout << output2.abc[i] << ",";
		//}
		//output = componentFactory.getComponentData<test1Type>(a);
		//output2 = componentFactory.getComponentData<test2Type>(a);
		////std::cout << "a has data " << output.x << ", " << output.y << " and ";
		//for (std::size_t i{}; i < output2.abc.size(); ++i) {
		//	std::cout << output2.abc[i] << ",";
		//}

		//componentFactory.serializeEntity(a);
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
		//Renderer::DrawSquare(Vec2{ -1.0, 1.0f }, 0.0f, Vec2{ 1.0f, 1.0f }, 1.0f, 1.0f, 1.0f);
		//Renderer::DrawCircle(Vec2{ 0.0f, 0.0f }, Vec2{ 1.0f, 1.0f }, 1.0f, 0.0f, 0.0f);
		systemManagerType::getInstance().update();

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


		ImGui::SetNextWindowSize(ImVec2(500, 500));
		ImGui::Begin("ImGui Debugging Window");
		ImGui::Text("Any Debugging Output");



		///////////////////////////////////////////////////////////////////

			// Update the input states




		//std::cout << "\nMouse position: (" << mouseX << ", " << mouseY << ")" << std::endl;



		//////////////////////////////////////////////////////////////////
		ImGui::End();


		ImGui::Begin("Test");

		ImGui::ColorPicker3("Background Color", bg);

		signatureType renderSignature = systemManagerType::getInstance().getSignature(systemIDType::renderingSysID);
		std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);
		ImGui::Checkbox("Render Background", &setBackground);

		if (ImGui::Button("Add Game Object")) {
			componentFactory.addSquareEntity();

			std::cout << "Add game object" << std::endl;
		}
		if (ImGui::Button("Delete Game Object")) {
			// Delete the selected game object
			// != -1
			if (selectedEntity != -1) {
				componentFactory.removeEntity(selectedEntity);
				auto it = std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity);
				if (it != entitiesArr.end()) {
					int index = std::distance(entitiesArr.begin(), it);
					if (index < entitiesArr.size() - 1)
						selectedEntity = entitiesArr[index + 1];
					else if (index > 0) {
						selectedEntity = entitiesArr[index - 1];
					}
					else {
						selectedEntity = -1;
					}

					entitiesArr.erase(it);
				}
			}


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


		ImGui::End();


		ImGui::Render();
		//systemManagerType::getInstance().render();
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

		systemManagerType::getInstance().terminate();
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
