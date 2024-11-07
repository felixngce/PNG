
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


#include "GraphicsInclude.h"
#include "Factory.h"
#include "Entity.h"
#include "Debug.h"
#include "GuiFile.h"
#include "NewInputHandler.h"
#include "HUDSystem.h"
#include "Assets.h"
#include "System.h"
#include <limits>
//temp
#include <iostream>
#include <chrono>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
#include "fmod.hpp"
#include "fmod_studio.hpp"
#include "fmod_errors.h"

#include "Vector3D.h"
#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "Maths.h"
#include "Rendering.h"
#include "Physics.h"
#include "Font.h"
#include "Audio.h"



namespace png {

	const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	float bg[3];
	bool engineType::setBackground = false;
	bool engineType::setDrawDebug = false;
	GLuint engineType::gameTextureID{};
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
		////test output is here
		///* Create object for math vector3d testing */
		//Vector3DType vector3d;
		//VectorTests += vector3d.vector3dTestCases();

		/****Engine component Init****/
		window->init();
		glfwMakeContextCurrent(window->ptr_window);
		componentFactory.init();
		assetsManager.init();
		systemManager.init();

		//input handling
		InputHandler::init(window->ptr_window);
		// Register onKeyPress as a listener for KeyEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), onKeyPress);
		// Register onMouseButtonEvent as a listener for MouseButtonEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), onMouseButtonPress);


		// Register onMouseMove as a listener for MouseMoveEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseMoveEvent), onMouseMove);

		gui::init(window->ptr_window);
		/*****************************/

		running = true;
		/*************/

		FontRenderer::Init();
		FontRenderer::LoadFont("../BrawlerRegular.ttf", 48);
		FontRenderer::SetupRenderData();

		return kOk;
	}
	void TestImGuiMenu() {
		//IMGUI_DEMO_MARKER("Examples/Menu");
		//ImGui::MenuItem("(demo menu)", NULL, false, false);
		if (ImGui::MenuItem("New")) {}
		if (ImGui::MenuItem("Open", "Ctrl+O")) {}
		if (ImGui::BeginMenu("Open Recent"))
		{
			ImGui::MenuItem("file_1.cpp");
			ImGui::MenuItem("file_2.inl");
			ImGui::MenuItem("file_3.h");
			if (ImGui::BeginMenu("More.."))
			{
				ImGui::MenuItem("Files");
				ImGui::MenuItem("Assets");
				if (ImGui::BeginMenu("Recurse.."))
				{
					TestImGuiMenu();
					ImGui::EndMenu();
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenu();
		}
		if (ImGui::MenuItem("Save", "Ctrl+S")) { }
		if (ImGui::MenuItem("Save As..")) {}
	}


	void engineType::run() {

		glfwMakeContextCurrent(window->ptr_window);


		glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);

		gui::load();
		gui::begin("Dockspace");
		ImVec2 availableSize = ImGui::GetContentRegionAvail();

		ImTextureID texID = (void*)(intptr_t)gameTextureID;
		ImGui::Image(texID, availableSize);

		// Get the window position and size
		ImVec2 windowPos = ImGui::GetCursorScreenPos();
		ImVec2 windowSize = availableSize; // Size of the image

		// Get the current mouse position
		ImVec2 mousePos = ImGui::GetMousePos();

		// Check if the mouse is inside the image area
		// windowPos is bottomleft
		bool isMouseInside = (mousePos.x >= windowPos.x && mousePos.x <= windowPos.x + windowSize.x &&
			mousePos.y <= windowPos.y && mousePos.y >= windowPos.y - windowSize.y);

		// Handle mouse input if inside
		/*if (isMouseInside) {
		}*/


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

		// update physics system
		png::physicsSystem phySystemInstance(componentFactory);
		signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		//signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		//phySystemInstance.update(componentFactory.getEntitiesWithSignature(renderSignature));
		systemManager.update();

		gui::end();

		/******** Start of ImGui Left Side Dock (Tabs) *******/
		gui::beginWMenu("Tabs");
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("Menu"))
			{
				TestImGuiMenu();
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}

		gui::end();
		gui::begin("Background");

		ImGui::ColorPicker3("Pick Color", bg);
		const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();

		//const std::vector<prefabInfoType> entitiesArr = componentFactory.factoryType::getPrefabArray();
		
		//ImGui::Checkbox("Render Background", &setBackground);
		//ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);

		// if (ImGui::Button("Add Game Object")) {
		// 	eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
		// }
		//std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);
		ImGui::Checkbox("Render Background", &setBackground);
		ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);
		static std::vector<std::size_t> entitiesArr;

		if (ImGui::Button("Add Game Object")) {
			//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, [](){}));
			componentFactory.addSquareEntity();

			/*std::string prefabName = eventManager.executeQuery(baseQueryType<std::string>([&]() ->
			const std::string& {
				return componentFactory.getPrefabName();
			}));*/
			//std::cerr << "prefabName: " << prefabName << std::endl;
		}
		if (ImGui::Button("Delete Game Object")) {
			componentFactory.removeEntity(selectedEntity);
			pngDebug::output("Object Deleted");
			entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));

		}
		/*if (ImGui::Button("Delete Game Object")) {
			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));
		}*/
		if (ImGui::Button("Serialize Game Object")) {
			eventManager.queueEvent(baseEventType(eventType::kSerializeScene, eventCategoryType::kFactoryEvent, []() {}));
		}
		if (ImGui::Button("DeSerialize Game Object")) {
			eventManager.queueEvent(baseEventType(eventType::kDeSerializeScene, eventCategoryType::kFactoryEvent, []() {}));
		}
		/////Test usage to get prefab name or ID///////
		if (ImGui::Button("test print prefab name")) {
			//const std::vector<prefabInfoType>& prefabArrayRf = componentFactory.getPrefabArray();
			for (std::size_t i{}; i < prefabArrayRf.size(); ++i) {
				std::string name = prefabArrayRf[i].prefabName;
				pngDebug::output(name, 100, 100, 0);
				std::cout << name << std::endl;
			}

		}

		

		static int entityCount = 0;

		static int currItemIndex = -1;
		std::string objectName = "GameObject";
		size_t maxEntity = componentFactory.getMaxEntity();
		for (std::size_t i{}; entitiesArr.size() < componentFactory.getEntityCount() && i < maxEntity; ++i) {
			//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
			if (std::count(entitiesArr.begin(), entitiesArr.end(), i)<=0 && componentFactory.getEntityStatus(i) == entityStatus::kIsActive) {
				//(componentFactory.isEntity(i))
				entityCount++;
				entitiesArr.emplace_back(i);
				
			}
			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}
		

		//System gets each entity's data based on matching signature

		// Create the ImGui Combo dropdown list
		if (ImGui::BeginCombo(" ", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(selectedEntity)).c_str() : "Select Object")) {
			for (int i = 0; i < entitiesArr.size(); i++) {
				bool isSelected = (currItemIndex == entitiesArr[i]);

				if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
					currItemIndex = entitiesArr[i];  // Update the selected item
					selectedEntity = entitiesArr[i];  // Save the selected item
				}
				/*if (ImGui::Selectable((objectName + std::to_string(i)).c_str(), isSelected)) {
					currItemIndex = i;
					selectedEntity = i;
				}*/
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
			}
			ImGui::EndCombo();
		}


		gui::end();
		gui::begin("File Space");
		gui::end();

		gui::render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		/* End of ImGui code chunk*/


/* -------------------------------------------start of audio FMOD code -------------------------------------------*/

		FMOD_RESULT result;
		FMOD::System* pSystem = nullptr;

		result = FMOD::System_Create(&pSystem);

		if (result != FMOD_OK) {
			std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
			exit(-1);
		}

		pSystem->init(32, FMOD_INIT_NORMAL, nullptr);
		if (result != FMOD_OK) {
			std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
			exit(-1);
		}

		std::string audioFilePath = "../Extern/Assets/Mini-Level-Starting-Breath_1.wav";

		FMOD::Sound* pSound = nullptr;
		// directory load sound



		// Load sound from the relative path
		result = pSystem->createSound(audioFilePath.c_str(), FMOD_DEFAULT, nullptr, &pSound);
		if (result != FMOD_OK) {
			std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
			exit(-1);
		}

		FMOD::Channel* pChannel = nullptr;

		if (png::audioEngine::audioSound == 1) {
			result = pSystem->playSound(pSound, nullptr, false, &pChannel);

			if (result == FMOD_OK)
			{
				std::cout << "Sound is Playing" << std::endl;
				png::audioEngine::audioSound == 0;
			}
		}

		bool bIsPlaying = true;

		while (bIsPlaying)
		{
			pChannel->isPlaying(&bIsPlaying);
			pSystem->update();
		}

		std::cout << result << std::endl;

		// if key is pressed, play the audio


		/*InputEvents::Event keyPressEvent;
		keyPressEvent.key = GLFW_KEY_5;
		keyPressEvent.action = InputEvents::Action::PRESS;
		audioEngine::soundKeyPress(keyPressEvent);*/

		//InputEvents::Event event;
		//if (getNextEvent(event)) {  // getNextEvent should fetch the latest key event
		//	audioEngine::processKeyEvents(event); // Call your key processing function
		//}




		// --------------------working with own system --------------------// 

		// initialise audioEngine
		//png::audioEngine::init();

		//// load the audio file
		//                               // path     // 3d  // looping  // loaded into mem
		//png::audioEngine::loadSound("testaudio.wav", false, false, false);
		//

		//std::cout << "Press 5, 6, 7, or 8 to play audio.\n";

		//char input;
		//bool running = true;

		//while (running) {
		//	std::cin >> input; // input handling

		//	switch (input) {
		//	case '5':
		//		png::audioEngine::playSound("testaudio.wav", { 0, 0, 0 }, 0.0f);
		//		std::cout << "5 ispressed" << std::endl;
		//		break;
		//	/*case '6':
		//		png::audioEngine::playSound("audio2.mp3", { 0, 0, 0 }, 0.0f);
		//		std::cout << "6 ispressed" << std::endl;
		//		break;
		//	case '7':
		//		png::audioEngine::playSound("audio3.mp3", { 0, 0, 0 }, 0.0f);
		//		std::cout << "7 ispressed" << std::endl;
		//		break;
		//	case '8':
		//		png::audioEngine::playSound("audio4.mp3", { 0, 0, 0 }, 0.0f);
		//		std::cout << "8 ispressed" << std::endl;
		//		break;*/
		//	
		//	default:
		//		std::cout << "Invalid input. Press 5, 6, 7, or 8 to play audio.\n";
		//		break;
		//	}

		//	// Update the audio engine
		//	png::audioEngine::update();
		//}

		//png::audioEngine::terminate();

		//------------------------------------------------------------------------------------------------//

		//png::audioEngine::loadSound("Extern/Assets/Mini-Level-Starting-Breath_1.wav");

		// create instance and create path
		//png::audioEngine audio;
		//std::string sfx_01 = R"(C:\github\team_png_f24\PNG_Project\Extern\Assets\Mini-Level-Starting-Breath_1.wav)";
		//std::string sfx_01 = "Extern/Assets/Mini-Level-Starting-Breath_1.wav";

		//std::cout << "Loading sound from: " << sfx_01 << std::endl;


		// loading
		//audio.loadSound(sfx_01, true, false, false); // 2D, non-looping, non-stream



		// Play audio and check result
		//if (!audio.playSound(sfx_01, { 0, 0, 0 }, 0.5f)) {
		//	std::cerr << "Failed to play sound: " << sfx_01 << std::endl;
		//}

		//int channelId = png::audioEngine::playSound("Extern/Assets/Mini-Level-Starting-Breath_1.wav", { 0.0f, 0.0f, 0.0f }, 1.0f);


		// music
		//audio.loadSound("path/to/your/audio1.wav", true, false, false);
		// sfx01
		//audio.loadSound("Extern/Assets/Mini-Level-Starting-Breath_1.wav", true, false, false);


		// sfx02
		//audio.loadSound("path/to/your/audio3.wav", true, false, false);
		// sfx03
		//audio.loadSound("path/to/your/audio3.wav", true, false, false);




		// Run the audio update loop to keep audio playing

		while (true) {
			png::audioEngine::update();

			// Stop loop condition to be added here
			//
			/*
			if (//some stop condition that i hvnt do//) {
				isRunning = false;
			}
			*/
		}

		/*------------------------------------------- end of audio FMOD code ------------------------------------*/

	

		/* Swap front and back buffers */
		glfwSwapBuffers(window->ptr_window);
		/****** Render End*******/

		/* Poll for and process events */
		glfwPollEvents();
		eventManager.dispatchEvent();

		//Check for whether engine continue
		if (glfwWindowShouldClose(window->ptr_window)) {
			quit();
		}

		return;
	}

	void engineType::unload() {
		gui::unload();
		systemManager.terminate();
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
