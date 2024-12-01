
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
	ImVec2 engineType::windowPos{ 0,0 };
	ImVec2 engineType::windowSize{ 0,0 };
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
				std::cout << "Editor Mode" << std::endl;
		#else
				engineMode = kPlay;
				std::cout << "Game Runtime Mode" << std::endl;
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
		gui::init(window->ptr_window);
		GLHelper::windowStatus = window->ptr_window;
		//GLHelper::toggleFullscreen(window->ptr_window);
		
		//glfwSetWindowFocusCallback(window->ptr_window, inputLogicSystemType::windowFocusCallback);

		/*****************************/

		currentContext.init();

		//================ FONT RENDERING ================//
		RenderBatch::Init();
		FontRenderer::Init();


		if (!FontRenderer::LoadFont(fontPath, fontSize, 27)) {
			std::cerr << "Failed" << std::endl;
		}
		//================ FONT RENDERING ================//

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



		if (InputHandler::faded == true) {
			sceneManager.changeScene("Game_Libra_01");
			InputHandler::faded = false;
			InputHandler::fade = false;
		}
		/*------------------------------------------- end of scene manager code ------------------------------------*/

		gui::load();

		ImGui::Begin("Dockspace",nullptr, (ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize));
		ImVec2 availableSize = currentContext.getEditorContext().getAvailableSize();
		ImVec2 screenPos = currentContext.getEditorContext().getWindowPosition();

		// Query the framebuffer size
		GLint viewport[4];
		glGetIntegerv(GL_VIEWPORT, viewport);
		availableSize = ImVec2(viewport[2] / 2.f, viewport[3] / 2.f);
		InputHandler::isMouseInScreen(screenPos, availableSize); // Update scene mouse position
		ImTextureID texID = (void*)(intptr_t)currentContext.getEditorContext().gameTextureID;

		// Render the texture at the framebuffer's size
		ImGui::Image(texID, availableSize);


		// Check if mouse is in the screen, print the x and y coordinates
		
		// Check if mouse is in the screen, print the x and y coordinates

		//
		if (InputHandler::isEntityDragging) {
			InputHandler::getScenePosition(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
			InputHandler::mouseDragOffset = ImVec2(static_cast<float>(InputHandler::mouseDragPressPosx - InputHandler::mousePrevPos.x), static_cast<float>(InputHandler::mouseDragPressPosy - (InputHandler::mousePrevPos.y)));
			//std::cout << "\nPress x: " << InputHandler::mouseDragPressPosx << ", Press y: " << InputHandler::mouseDragPressPosy;
			//std::cout << "\nOffset x: " << InputHandler::mouseDragOffset.x << ", Offset y: " << InputHandler::mouseDragOffset.y;
			InputHandler::mouseDragOffset = { 0.0, 0.0 };
		}
		// Get the current mouse position
		//double mousePosx;
		//double mousePosy;
		//InputHandler::getMousePosition(mousePosx, mousePosy);
		//std::cout << "mousePosx = " << mousePosx << ", mousePosy = " << mousePosy;



		gui::end();
		//ImGui::PopStyleVar(1); // Restore previous style


		//ImGui Start, all codes and system calls should be between this and 
		// the gui::end to output to the gui debugging window
		

		gui::beginWMenu("Tabs");
		static char buf[64] = "Default";
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("Menu"))
			{
				if (ImGui::MenuItem("Save As..", "DefaultScene")) {
					componentFactory.serializeAllEntity(buf);
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();

		}
		ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);

		ImGui::Text("Default Filename will be ");
		ImGui::Text("DefaultScene.json.");
		ImGui::Text("File will be overwritten if an ");
		ImGui::Text("existing file name is given.");
		gui::end();
		gui::begin("Text");
		gui::contentBrowserPanel s1; // Create an instance of the contentBrowserPanel
		if (!s1.getCurrSceneName().empty()) {
			strncpy_s(buf, sizeof(buf), s1.getCurrSceneName().c_str(), _TRUNCATE); // Safely copy and truncate if necessary
		}
		buf[sizeof(buf) - 1] = '\0'; // Ensure null-termination
		ImGui::InputTextWithHint("Text", "Add text here", globalText, 256);
		static bool add = false;
		add = ImGui::Button("Add Text");
		gui::end();
		gui::begin("Audio");
		//const std::vector<float> vol{};
		/*ImVec2 vol;
		ImGui::BeginListBox("Audio", vol);
		ImGui::EndListBox();*/
		//const std::unordered_map<std::string, audioType>& assetsManager.getAllAssets<audioType>();
		static float sfxVol = 0.5;
		static float masterSFXVol = 0.5;
		static float masterBGMVol = 0.5;
		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
		//static std::vector<std::size_t> prefabArr;
		static int selectedPrefab = NO_ENTITY;
		static int prefabCount = 0;

		static int entityCount = 0;
		static int currItemIndex = NO_ENTITY;
		static int texItemIndex = NO_ENTITY;
		static std::string curScript = "";
		static int audioBGMItemIndex = NO_ENTITY;
		static int audioSFXItemIndex = NO_ENTITY;

		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
		//ImGui::DebugStartItemPicker();
		//const std::vector<prefabInfoType> entitiesArr = componentFactory.factoryType::getPrefabArray();

		//ImGui::Checkbox("Render Background", &setBackground);
		//ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);

		// if (ImGui::Button("Add Game Object")) {
		// 	eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
		// }
		//std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);

		//static std::vector<std::size_t> entitiesArr;
		//System gets each entity's data based on matching signature

		for (std::size_t i{}; entitiesArr.size() < componentFactory.getEntityCount() && i < componentFactory.getMaxEntity(); ++i) {
			//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
			if (std::count(entitiesArr.begin(), entitiesArr.end(), i) <= 0 && componentFactory.entityIsActive(i)) {
				//(componentFactory.isEntity(i))
				entityCount++;
				entitiesArr.emplace_back(i);




				//=========================================TEMPORARY TESTING FOR COLLISION=======================================================

			}
			//if (std::count(entitiesArr.begin(), entitiesArr.end(), i) <= 0 && componentFactory.getEntityStatus(i) == entityStatus::kIsPrefab) {
			//	//(componentFactory.isEntity(i))
			//	prefabCount++;
			//	prefabArr.emplace_back(i);
			//}
		
			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}
		for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i) {
			prefabArr.emplace_back(i);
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
				//std::cout << "Selected Pos: " << selectedPos.pos.x << ", " << selectedPos.pos.y << std::endl;
				//std::cout << "Grid Pos: " << gridPos.pos.x << ", " << gridPos.pos.y << std::endl;
				//std::cout << "Grid Width: " << gridColliBox.width << ", Grid Height: " << gridColliBox.height << std::endl;
				if (physicsSystem::isTileInGrid(Vector2DType{ selectedPos.pos.x,selectedPos.pos.y },
					Vector2DType{ gridPos.pos.x ,gridPos.pos.y }, gridColliBox.width, gridColliBox.height)) {
					std::cout << "Collision detected" << std::endl;
					componentFactory.setComponent<positionComponentType>(selectedEntity, gridPos);
					
				}
				else {
					std::cout << "No Collision" << std::endl;
				}
			}
		}
		//=========================================TEMPORARY TESTING FOR COLLISION=======================================================

		/*Start Assets Explorer Here*/
		/*static gui::contentBrowserPanel s;
		s.gui::contentBrowserPanel::fileExplorer(componentFactory, eventManager);*/
		ImGui::Begin("Assets Explorer", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
		//ImGui::Begin("Assets Explorer", 0);
		static std::filesystem::path assetsPath = "../Extern/Assets";
		static std::filesystem::path mCurrentDirectory = "../Extern/Assets";
		if (mCurrentDirectory != std::filesystem::path(assetsPath)) {
			if (ImGui::Button("<-")) {
				mCurrentDirectory = mCurrentDirectory.parent_path();
			}
		}
		for (auto& directoryEntry : std::filesystem::directory_iterator(mCurrentDirectory)) {
			const auto path = directoryEntry.path();
			auto relativePath = std::filesystem::relative(path, assetsPath);
			std::string relativePathString = relativePath.string();
			if (directoryEntry.is_directory()) {
				if (ImGui::Button(relativePathString.c_str())) {
					mCurrentDirectory /= path.filename();
				}
			}
			else {
				if (ImGui::Button(relativePathString.c_str())) {
					std::string s = relativePathString.substr(0, relativePathString.find_first_of("\\"));
					if (s == "Scene") {
						for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
							if (componentFactory.getEntityCount() == 0) {
								break;
							}
							if (componentFactory.entityIsActive(i)) {
								componentFactory.removeEntity(i);
							}
						}
						//componentFactory.removeEntity(selectedEntity);
						//pngDebug::output("All Objects Deleted");
						entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
						png::currentContextType::getInstance().getEditorContext().reloadIndex = true;
						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
					
						//double sleepTime = (fpsControl.getElapsedTime() - fpsControl.getCurrentTime()) / 2;
						//std::this_thread::sleep_for(std::chrono::duration<double>(1));
						//InputHandler::fade = true;

						componentFactory.deserializeAllEntity("../Extern/Assets/Scene/" + relativePathString.substr(relativePathString.find_last_of("\\") + 1));
						std::string fileName = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						size_t dotPosition = fileName.find_last_of('.');
						//systemManager.renderingSystem->toggleFade();
						InputHandler::fade = false;

						/*for (int i = 0; i < 10; i++) {
							systemManager.renderingSystem->drawFadeInOut();
						}*/

						// Remove the extension if a dot is found
						if (dotPosition != std::string::npos) {
							fileName = fileName.substr(0, dotPosition);
							std::string currSceneName = fileName;
						}
						selectedEntity = NO_ENTITY;
						entitiesArr.clear();
						//renderingSystemType::drawFadeInOut();
						//RenderBatch::DrawQuad({ 0, 0 }, { GLHelper::width, GLHelper::height }, { 255, 0, 0, 255 }, 0, 0, 0, GLHelper::width, 0, GLHelper::width, GLHelper::height, 0, GLHelper::height);

					}
					if (s == "Prefab") {
						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						componentFactory.loadPrefab(relativePathString.substr(relativePathString.find_last_of("\\") + 1));

					}
				}
			}
		}
		ImGui::End();
		/*End Assets Explorer Here*/

		static std::vector<std::string> texKeys;
		static std::vector<std::string> audioKeys;
		static std::vector<std::string> audioBGMKeys;
		static int texCount = 0;
		static int audioSFXCount = 0;
		static int audioBGMCount = 0;
		static int selectedTex = 0;
		static int selectedSFXAudio = 0;
		static int selectedBGMAudio = 0;
		//static int selectedPrefab = NO_ENTITY;
		static bool checkBox = false;
		static std::vector<float> extremeSizes = gui::getWindowSize();
		//ImGuiSliderFlags s = 3;
		static float scale[2] = { 0, 0 };
		static float rot[1] = { 0 };
		static float pos[2] = { 0 , 0 };
		static float zComp{};
		static float color[4] = { 0, 0, 0, 0 };

		static size_t ssRowsVar = 0;
		static size_t ssColumnsVar = 0;
		static float animationSpeedVar{};



		//std::string objectName = "GameObject";
		// Load all texture assets for material
		assetsManager.getFMODSystem();

		auto audioMap = assetsManager.getAllAssets<audioType>();
		static std::unordered_map<std::string, audioType> audioBGMMap{};
		for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end() && (audioSFXCount + audioBGMCount) < assetsManager.getAssetCount<audioType>(); ++i) {
			audioKeys.emplace_back(i->first);
			if ((i->second.type == audioType::SFX)) {
				++audioSFXCount;
			}
			if ((i->second.type == audioType::BGM)) {
				audioBGMMap.insert({ i->first, i->second });
				audioBGMKeys.emplace_back(i->first);
				++audioBGMCount;
			}
		}


		//Select fixed
		if (ImGui::BeginCombo("BGM", ((audioBGMItemIndex >= 0) && (assetsManager.getAssetCount<audioType>() > 0) && selectedBGMAudio < (audioBGMCount) ? (audioBGMKeys[selectedBGMAudio]).c_str() : "Select BGM Audio"))) {
			int ite = 0;
			for (std::unordered_map<std::string, audioType>::iterator i = audioBGMMap.begin(); i != audioBGMMap.end(); ++i, ite++) {
				if ((i->second.type == audioType::BGM)) {
					bool isSelected = (audioBGMItemIndex == ite);
					if (ImGui::Selectable((i->first).c_str(), isSelected)) {
						selectedBGMAudio = ite;  // Save the selected item
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					}
				}
			}

			ImGui::EndCombo();

		}/////////////////////////////
		//Select fixed
		if (selectedBGMAudio != NO_ENTITY && selectedBGMAudio != audioBGMItemIndex) {
			audioBGMItemIndex = selectedBGMAudio;  // Update the selected item	
			audioSystemType::changeBGM(audioBGMKeys[selectedBGMAudio]);
		}
		if (ImGui::SliderFloat("BGM Master Volume", &masterBGMVol, 0.0, 1.0, "%.2f")) {
			if (selectedBGMAudio != NO_ENTITY) {
				//auto& audioAsset = assetsManager.getAsset<audioType>(audioBGMKeys[selectedBGMAudio]);
				//audioAsset.
				//componentFactory.setComponent<audioComponentType>();
				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				audioType currBGMAudio = assetsManager.getAsset<audioType>(audioBGMKeys[selectedBGMAudio]);
				int bgmChannelId = audioSystemType::getChannelIdBySoundAsset(currBGMAudio.sound);

				audioSystemType::adjustBGM(masterBGMVol);
				audioSystemType::setChannelVolume(bgmChannelId, masterBGMVol, currBGMAudio.volume);
			}
		}

		if (ImGui::SliderFloat("SFX Master Volume", &masterSFXVol, 0.0, 1.0, "%.2f")) {
			if (selectedSFXAudio != NO_ENTITY) {
				/*auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
				audioAsset.volume = masterSFXVol;*/
				//componentFactory.setComponent<audioComponentType>();
				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				audioSystemType::adjustSFX(masterSFXVol);

			}
		}


		//Select fixed
		if (ImGui::BeginCombo("Audio", ((audioSFXItemIndex >= 0) && (assetsManager.getAssetCount<audioType>() > 0) && selectedSFXAudio < (audioSFXCount + audioBGMCount) ? (audioKeys[selectedSFXAudio]).c_str() : "Select SFX Audio"))) {
			int ite = 0;
			for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end(); ++i, ite++) {
				if ((i->second.type == audioType::SFX || i->second.type == audioType::BGM)) {
					bool isSelected = (audioSFXItemIndex == audioSFXCount);
					if (ImGui::Selectable((i->first).c_str(), isSelected)) {
						// Save the selected item
						selectedSFXAudio = ite;
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					}
				}
				//if ((i->second.type == audioType::BGM)) {
				//	bool isSelected = (audioBGMItemIndex == audioBGMCount);
				//	if (ImGui::Selectable((i->first).c_str(), isSelected)) {
				//		audioBGMItemIndex = ite;  // Update the selected item	
				//		selectedBGMAudio = ite;  // Save the selected item

				//	}
				//	if (isSelected) {
				//		ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				//	}
				//}
			}

			ImGui::EndCombo();

		}/////////////////////////////
		if (selectedSFXAudio != NO_ENTITY) {
			if (selectedSFXAudio != audioSFXItemIndex) {
				//audioBGMItemIndex = selectedBGMAudio;  // Update the selected item	
				audioSFXItemIndex = selectedSFXAudio;  // Update the selected item	
				/*audioSystemType::loadBank(audioKeys[selectedSFXAudio], FMOD_STUDIO_LOAD_BANK_NORMAL);
				audioSystemType::loadEvent(audioKeys[selectedSFXAudio]);
				audioSystemType::playEvent(audioKeys[selectedSFXAudio]);*/
				//auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
				//// Play the sound using FMOD
				//FMOD::Channel* channel = nullptr;
				//FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
				//	audioAsset.sound,
				//	nullptr,
				//	false,
				//	&channel
				//);

				//if (result != FMOD_OK) {
				//	std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << " while playing: " << audioKeys[selectedSFXAudio] << std::endl;
				//
				//}else

				//// Configure channel settings
				//if (channel) {
				//	float masterVolume = audioType::BGM ? audioSystemType::getBGM(): audioSystemType::getSFXMaster();
				//	channel->setVolume(masterVolume * audioAsset.volume); // Volume range: 0.0f to 1.0f
				//	channel->setMode(FMOD_LOOP_NORMAL); // Enables looping
				//	channel->setLoopCount(0); // Infinite loop for BGM, once for SFX
				//	//sgpImplementation->mChannels[sgpImplementation->mnNextChannelId++] = channel;
				//}
		

				//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
				//THIS LINE HERE
				//audioSystemType::playAudio(audioKeys[selectedSFXAudio]);
				//playAudio("Mini-Level-Starting-Breath_1");

			}

		
		}
		//Select fixed
		//Wrap in a component container
		//auto audioMap = assetsManager.getAllAssets<audioType>();
		//if (audioKeys.size() == 0) {
		//	for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end() ; ++i) {
		//		std::cout << "SFX Audio type" << i->second.type << std::endl;
		//		audioKeys.emplace_back(i->first);
		//		//texCount = 0;
		//	}
		//}
		//

		if (ImGui::SliderFloat("Audio Volume", &sfxVol, 0.0, 1.0, "%.2f")) {
			if (selectedSFXAudio != NO_ENTITY) {
				auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
				audioAsset.volume = sfxVol;

				int bgmChannelId = audioSystemType::getChannelIdBySoundAsset(audioAsset.sound);
				float masterVol = audioAsset.type == audioAsset.BGM ? audioSystemType::getBGM() : audioSystemType::getSFX();
				audioSystemType::setChannelVolume(bgmChannelId, masterVol, audioAsset.volume);
				//componentFactory.setComponent<audioComponentType>();
				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}

		if (selectedSFXAudio != NO_ENTITY) {
			auto audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
			sfxVol = audioAsset.volume;
		}
		/*if (selectedBGMAudio != NO_ENTITY) {
			auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedBGMAudio]);
			bgmVol = audioAsset.volume;
		}*/
		gui::end();
		gui::begin("Prefabs");

		static char prefabName[256] = "Prefab";
		//ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);

		ImGui::InputTextWithHint("Prefab Name", "Required to add Prefabs", prefabName, 256);
		if (ImGui::Button("Add Prefab")) {
			//Find first of inactive
			//for (std::size_t i{};i < maxEntity; ++i) {
				//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
				//if (componentFactory.getEntityStatus(i) == entityStatus::kInactive) {
			bool duplicate = false;
			std::string PrefabName{ prefabName };

			fileManagerType::getInstance().forEachFileInDirectory("../Extern/Assets/Prefab", [&duplicate, &PrefabName](const std::filesystem::directory_entry& file) {
				duplicate = file.path().stem().string() == PrefabName;
				});

			//for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i){
			////for (prefabInfoType item : prefabArrayRf) {
			//	if (componentFactory.getPrefabName(i) == PrefabName) {
			//		duplicate = true;
			//	}
			//}
			if (!duplicate && engineType::selectedEntity!= NO_ENTITY) {
				componentFactory.savePrefab(engineType::selectedEntity, PrefabName);
				////selectedEntity = NO_ENTITY; //Deselect whatever object is selected rn;
				////CHANGE THE ENTITY VALUES
				//xformComponentType xform;
				//xform.scale.x = scale[0];
				//xform.scale.y = scale[1];
				//xform.rotation = rot[0];
				//positionComponentType posData;
				//posData.pos.x = pos[0];
				//posData.pos.y = pos[1];

				//colorComponentType clrData;
				//clrData.r = color[0];
				//clrData.g = color[1];
				//clrData.b = color[2];
				//clrData.a = color[3];
				///*May add texture to prefab in the future
				//selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
				//texItemIndex++;*/
				//boxCollider2DComponentType colliData;
				//colliData.isGrid = checkBox;
				//colliData.width = 1.0f;
				//colliData.height = 1.0f;

				////int i = prefabArrayRf.end() - prefabArrayRf.begin();
				////componentFactory.setComponent<xformComponentType>(i, xform);
				////componentFactory.setComponent<positionComponentType>(i, posData);
				////componentFactory.setComponent<colorComponentType>(i, clrData);
				////componentFactory.setComponent<boxCollider2DComponentType>(i, colliData);

				//componentFactory.setPrefabComponent<xformComponentType>(newPrefabID, xform);
				//componentFactory.setPrefabComponent<positionComponentType>(newPrefabID, posData);
				//componentFactory.setPrefabComponent<colorComponentType>(newPrefabID, clrData);
				//componentFactory.setPrefabComponent<boxCollider2DComponentType>(newPrefabID, colliData);
			}
			else {
				ImGui::Text("Duplicate Detected. Unable to add");
			}


			//break;
		//}
	//}
		}
		//if (ImGui::Button("Save Prefab")) {
		//	componentFactory.savePrefab();
		//}
		//if (ImGui::Button("Delete Selected Prefab")) {
		//	if (selectedPrefab != NO_ENTITY) {
		//		componentFactory.removePrefab(selectedPrefab);
		//		//prefabArr[selectedPrefab];
		//	}
		//}
		/////Test usage to get prefab name or ID///////
		//if (ImGui::Button("test print prefab name")) {
		//	//const std::vector<prefabInfoType>& prefabArrayRf = componentFactory.getPrefabArray();
		//	for (std::size_t i{}; i < componentFactory.getPrefabCount(); ++i) {
		//		std::string name = componentFactory.getPrefabName(i);
		//	}

		//}
		// //Create the ImGui Combo dropdown list DO NOT DELETEEEEEEEEEEE
		//if (ImGui::BeginCombo("Prefab", componentFactory.getPrefabCount() > 0 && selectedPrefab != NO_ENTITY ? componentFactory.getPrefabName(selectedPrefab).c_str() : "Select Prefab")) {
		//	for (int i = 0; i < prefabArr.size(); i++) { //this loops through the prefabArray max size is size of prefab
		//		bool isSelected = (selectedPrefab == prefabArr[i]);
		//		if (ImGui::Selectable((componentFactory.getPrefabName(selectedPrefab)).c_str(), isSelected)) {
		//			selectedPrefab = prefabArr[i];  // Update the selected item
		//			//selectedPrefab = i;  // Save the selected item //Entity id might exceed this number
		//			//char* p = (prefabArrayRf[i].prefabName).data();
		//			selectedEntity = NO_ENTITY;
		//			strcpy_s(prefabName, (componentFactory.getPrefabName(selectedPrefab)).data());
		//			//prefabName = (prefabArrayRf[i].prefabName).data();
		//		}
		//		if (isSelected) {
		//			ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
		//		}

		//		//itemSelected = true;
		//	}
		//	ImGui::EndCombo();
		//}
		// 
		//if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(selectedEntity)).c_str() : currItemIndex == -2 ? "Background" : "Select Object")) {
		//	if (ImGui::Selectable("Background", true)) {
		//		currItemIndex = -2;
		//		selectedEntity = NO_ENTITY;
		//		ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
		//		for (int i = 0; i < 3; i++) {
		//			color[i] = bg[i];
		//		}
		//	}
		//	else {
		//		for (int i = 0; i < entitiesArr.size(); i++) {
		//			bool isSelected = (currItemIndex == entitiesArr[i]);
		//			if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
		//				currItemIndex = entitiesArr[i];  // Update the selected item
		//				selectedEntity = entitiesArr[i];  // Save the selected item
		//				selectedPrefab = NO_ENTITY;
		//			}
		//			if (isSelected) {
		//				ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
		//			}

		//			//itemSelected = true;
		//		}
		//	}


		//	ImGui::EndCombo();
		//}
		//HAVE TO HAVE A PREFAB DROPDOWN NOW	
		gui::end();
	
		gui::begin("Inspector");
		

		//static int entityCount = 0;
		//static int currItemIndex = NO_ENTITY;
		//static int texItemIndex = NO_ENTITY;

		//ImGui::DebugStartItemPicker();
		//const std::vector<prefabInfoType> entitiesArr = componentFactory.factoryType::getPrefabArray();

		//ImGui::Checkbox("Render Background", &setBackground);
		//ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);

		// if (ImGui::Button("Add Game Object")) {
		// 	eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
		// }
		//std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);
		
		//static std::vector<std::size_t> entitiesArr;
		//static std::vector<std::string> texKeys;
	

		ImGui::SeparatorText("Object");
		if (ImGui::Button("Add Game Object")) {
			//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, [](){}));
			componentFactory.addSquareEntity();
			pngDebug::output("Object Added");

			/*std::string prefabName = eventManager.executeQuery(baseQueryType<std::string>([&]() ->
			const std::string& {
				return componentFactory.getPrefabName();
			}));*/
			//std::cerr << "prefabName: " << prefabName << std::endl;

		}
		if (ImGui::Button("Clone Game Object")) {
			//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, [](){}));
			if (selectedEntity != NO_ENTITY) {
				componentFactory.cloneEntity(selectedEntity);
				pngDebug::output("Object Cloned");
			}
			else {
				pngDebug::output("Select a valid object!");
			}


			/*std::string prefabName = eventManager.executeQuery(baseQueryType<std::string>([&]() ->
			const std::string& {
				return componentFactory.getPrefabName();
			}));*/
			//std::cerr << "prefabName: " << prefabName << std::endl;

		}

		// If DEL key is pressed, delete the selected entity
		if (InputHandler::deleteCurrEntity && (componentFactory.entityIsValid(selectedEntity) && componentFactory.entityIsActive(selectedEntity))) {
			componentFactory.removeEntity(selectedEntity);
			entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));
			selectedEntity = NO_ENTITY;
			
			InputHandler::deleteCurrEntity = false;
		}
		if (ImGui::Button("Delete Game Object")) {
			if (selectedEntity != NO_ENTITY) {
				//eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

				componentFactory.removeEntity(selectedEntity);
				pngDebug::output("Object Deleted");
				entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));
				selectedEntity = NO_ENTITY;
				selectedTex = NO_ENTITY;
				texItemIndex = NO_ENTITY;
				currItemIndex = NO_ENTITY;
				//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

			}

		}

		if (ImGui::Button("Delete All Game Objects")) {
			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

			//componentFactory.removeEntity(selectedEntity);
			pngDebug::output("All Objects Deleted");
			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
			selectedEntity = NO_ENTITY;
			currItemIndex = NO_ENTITY;
			//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

		}
		/*if (ImGui::Button("Delete Game Object")) {

		eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));
		}*/
		/*if (ImGui::Button("Serialize Game Object (Save & Clear)")) {
			eventManager.queueEvent(baseEventType(eventType::kSerializeScene, eventCategoryType::kFactoryEvent, []() {}));
			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
			selectedEntity = NO_ENTITY;
			currItemIndex = NO_ENTITY;
		}*/
		//if (ImGui::Button("Deserialize Game Object (Load)")) {
		//	eventManager.queueEvent(baseEventType(eventType::kDeSerializeScene, eventCategoryType::kSceneEvent, []() {}));

		//}



		if (selectedEntity != NO_ENTITY) {
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(selectedEntity);
			textureComponentType texData = componentFactory.getComponentData<textureComponentType>(selectedEntity);
			boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(selectedEntity);
			spriteSheetComponentType spriteSheetData = componentFactory.getComponentData<spriteSheetComponentType>(selectedEntity);

			scale[0] = xformData.scale.x;
			scale[1] = xformData.scale.y;
			rot[0] = xformData.rotation;
			pos[0] = posData.pos.x;
			pos[1] = posData.pos.y;
			zComp = static_cast<float>(posData.layer);
			color[0] = colorData.r;
			color[1] = colorData.g;
			color[2] = colorData.b;
			color[3] = colorData.a;
			selectedTex = static_cast<int>(std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin());
			ssRowsVar = spriteSheetData.rows;
			ssColumnsVar = spriteSheetData.columns;
			animationSpeedVar = spriteSheetData.animationSpeed;
			texItemIndex++;
			checkBox = colliData.isGrid;

		} 
		//ideally add or delete component
		
		// else if (selectedPrefab != NO_ENTITY) {
		// 	xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedPrefab);
		// 	positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedPrefab);
		// 	colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(selectedPrefab);
		// 	textureComponentType texData = componentFactory.getComponentData<textureComponentType>(selectedPrefab);
		// 	boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(selectedPrefab);
		// 	scale[0] = xformData.scale.x;
		// 	scale[1] = xformData.scale.y;
		// 	rot[0] = xformData.rotation;
		// 	pos[0] = posData.pos.x;
		// 	pos[1] = posData.pos.y;
		// 	color[0] = colorData.r;
		// 	color[1] = colorData.g;
		// 	color[2] = colorData.b;
		// 	color[3] = colorData.a;
		// 	//selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
		// 	texItemIndex++;
		// 	checkBox = colliData.isGrid;


	//	}

		ImGui::SeparatorText("Set Camera Position");
		if (recalculate) {
			cachedCamInputWidth = ImGui::GetContentRegionAvail().x / 3.0f;
		}

		ImGui::PushItemWidth(cachedCamInputWidth - 10); // Slightly reduce to account for spacing
			ImGui::InputFloat("##X", &camera.getPosition().x, 10.0f, 10.0f, "%.0f");
			ImGui::SameLine();
			ImGui::InputFloat("##Y", &camera.getPosition().y, 10.0f, 10.0f, "%.0f");
			ImGui::SameLine();
			ImGui::InputFloat("##Z", &camera.getOrthographicSize(), 10.0f, 10.0f, "%.0f");
			ImGui::PopItemWidth(); // Reset width for subsequent widgets

			camera.setOrthographicSize(std::clamp(camera.getOrthographicSize(), 10.f, 3000.f));

			//ImGui::InputFloat("Z Position", &camera.z, 0.1f, 1.0f, "%.2f");
		

		// }
		ImGui::SeparatorText("Settings");
	

		/// <summary>
		/// COLOR PICKER FOR BACKGROUND & OBJECTS (IF TEXTURE COLOR IS MODIFIABLE)
		/// </summary>
		//ImGui::ColorPicker4("Color Picker", color);

		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
			if (selectedEntity != NO_ENTITY) {
				xformComponentType xformData;
				xformData.rotation = rot[0];
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}

		ImGui::SeparatorText("Position");

		float inspectorWidth = ImGui::GetContentRegionAvail().x / 3.0f - 10; // Adjust width
		ImGui::PushItemWidth(inspectorWidth);

		// InputFloat fields for position
		bool posChanged = false;
		bool zChanged = false;
		if (ImGui::InputFloat("##posX", &pos[0], 10.0f, 10.0f, "%.2f")) {
			posChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##posY", &pos[1], 10.0f, 10.0f, "%.2f")) {
			posChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##posZ", &zComp, 1.0f, 1.0f, "%1.f")) {
			zChanged = true;
		}

		if (posChanged && selectedEntity != NO_ENTITY) {
			positionComponentType posData;
			posData.pos.x = pos[0];
			posData.pos.y = pos[1];
			posData.layer = static_cast<std::size_t>(zComp);
			componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		}

		if (zChanged && selectedEntity != NO_ENTITY) {
			positionComponentType posData;
			posData.pos.x = pos[0];
			posData.pos.y = pos[1];
			posData.layer = static_cast<std::size_t>(zComp);
			componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		}


	
		/// <summary>
		/// SCALE, ROTATE & TRANSLATE SLIDERS OF TEXTURE/OBJECT
		/// </summary>
		/// 
		ImGui::SeparatorText("Scale");
		bool scaleChanged = false;
		if (ImGui::InputFloat("###ScaleX", &scale[0], 0.5f, 0.5f, "%.2f")) {
			scaleChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##ScaleY", &scale[1], 0.5f, 0.5f, "%.2f")) {
			scaleChanged = true;
		}

		if (scaleChanged && selectedEntity != NO_ENTITY) {
			xformComponentType xformData;
			xformData.scale.x = scale[0];
			xformData.scale.y = scale[1];
			xformData.rotation = rot[0];
			componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
		}

		ImGui::PopItemWidth();

		/*if (ImGui::SliderFloat2("Scale", scale, 0.1, 10.0, "%.2f")) {
			if (selectedEntity != NO_ENTITY) {
				xformComponentType xformData;
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				xformData.rotation = rot[0];

				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}*/



		


		//ImGui::PushItemWidth(cachedCamInputWidth - 10); // Slightly reduce to account for spacing


		//if ((selectedEntity == NO_ENTITY) && componentFactory.entityIsActive(selectedEntity)) { // For drag and drop
			// Move the camera when no entity is selected
			//Camera::getInstance().updatePositionFromOffset(Vector2DType(InputHandler::mouseDragOffset.x, InputHandler::mouseDragOffset.y));
		//}
		/*else if (selectedEntity != NO_ENTITY) {
			// Update the position component for the selected entity
			positionComponentType posDragAndDrop;

			// Get the camera's current position and projection properties
			const Camera& camera = Camera::getInstance();
			glm::vec3 cameraPos = camera.getPosition();

			float aspectRatio = camera.getWidth() / camera.getHeight();
			float orthoScale = camera.getOrthographicSize();

			// Convert screen-space drag offset to world-space relative to the camera
			float worldOffsetX = InputHandler::mouseDragOffset.x * (2.0f * orthoScale * aspectRatio / camera.getWidth());
			float worldOffsetY = InputHandler::mouseDragOffset.y * (2.0f * orthoScale / camera.getHeight());

			// Update the object's position relative to the camera
			posDragAndDrop.pos.x = pos[0] + worldOffsetX + cameraPos.x;
			posDragAndDrop.pos.y = pos[1] + worldOffsetY + cameraPos.y;

			// Update the entity's position component
			componentFactory.setComponent<positionComponentType>(selectedEntity, posDragAndDrop);
		}


		if ((selectedEntity == NO_ENTITY) && png::factoryType::entityIsActive) { //for drag and drop
			positionComponentType posDragAndDrop;

			posDragAndDrop.pos.x = pos[0] + InputHandler::mouseDragOffset.x;
			posDragAndDrop.pos.y = pos[1] + InputHandler::mouseDragOffset.y;


			componentFactory.setComponent<positionComponentType>(selectedEntity, posDragAndDrop);

		}*/

		if (selectedEntity == NO_ENTITY) { //Change the color for background only when nothing is selected
			if (currItemIndex == -2) {
				for (int i = 0; i < 3; i++) {
					bg[i] = color[i];
				}
			}

		}
		else {
			colorComponentType clr{};
			clr.r = color[0];
			clr.g = color[1];
			clr.b = color[2];
			clr.a = color[3];
			componentFactory.setComponent<colorComponentType>(selectedEntity, clr);
		}
		std::string objectName = "GameObject";
		// Load all texture assets for material
		auto texMap = assetsManager.getAllAssets<textureType>();
		if (texKeys.size() == 0) {
			for (std::unordered_map<std::string, textureType>::iterator i = texMap.begin(); i != texMap.end(); ++i) {
				texKeys.emplace_back(i->first);
				//texCount = 0;
			}
		}

		// Recalculate texItemIndex and selectedTex based on the current selectedEntity
		if (selectedEntity != NO_ENTITY) {
			if (componentFactory.hasComponent<textureComponentType>(selectedEntity)) {
				auto& texComponent = componentFactory.getComponentData<textureComponentType>(selectedEntity);

				// Find the index of the currently assigned texture in texMap
				int index = 0;
				bool found = false;
				for (auto it = texMap.begin(); it != texMap.end(); ++it, ++index) {
					if (it->first == texComponent.textureName) {
						texItemIndex = index;   // Update the selected index
						selectedTex = index;    // Update the selected texture index
						found = true;
						break;
					}
				}
				if (!found) {
					// Texture not found in texMap
					texItemIndex = NO_ENTITY;
					selectedTex = NO_ENTITY;
				}
			}
			else {
				// No texture assigned to this entity
				texItemIndex = NO_ENTITY;
				selectedTex = NO_ENTITY;
			}
		}
		else {
			// No entity selected
			texItemIndex = NO_ENTITY;
			selectedTex = NO_ENTITY;
		}

		// Prepare the texture name to display
		std::string currentTextureName = "Select Texture";
		if (texItemIndex >= 0 && static_cast<std::size_t>(texItemIndex) < texMap.size()) {
			auto it = texMap.begin();
			std::advance(it, texItemIndex);
			currentTextureName = it->first;
		}

		// Display the combo box
		if (ImGui::BeginCombo("Material", currentTextureName.c_str())) {
			int index = 0;
			for (auto it = texMap.begin(); it != texMap.end(); ++it, ++index) {
				bool isSelected = (texItemIndex == index);
				if (ImGui::Selectable(it->first.c_str(), isSelected)) {
					texItemIndex = index;  // Update the selected item
					selectedTex = index;   // Save the selected item

					textureComponentType texComponentData{};
					texComponentData.textureName = it->first;

					if (selectedEntity != NO_ENTITY) {
						componentFactory.setComponent<textureComponentType>(selectedEntity, texComponentData);
					}
				}

				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
			}
			ImGui::EndCombo();
		}


		ImGui::SeparatorText("SpriteSheet");
		// InputFloat fields for position
		bool ssRowsChanged = false;
		bool ssColumnsChanged = false;
		bool ssAnimationSpeed = false;
		if (ImGui::InputScalar("##SSrows", ImGuiDataType_U64, &ssRowsVar)) {
			ssRowsChanged = true;
		}
		if (ImGui::InputScalar("##SScolumns", ImGuiDataType_U64, &ssColumnsVar)) {
			ssColumnsChanged = true;
		}
		if (ImGui::InputFloat("##SSanimationSpeed", &animationSpeedVar, 0.5f, 0.5f, "%.1f")) {
			ssAnimationSpeed = true;
		}

		if (ssRowsChanged && selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
		}

		if (ssColumnsChanged && selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
		}
		if (ssAnimationSpeed && selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
		}


		if (selectedEntity != NO_ENTITY) {
			// Retrieve the script component of the selected entity
			if (componentFactory.hasComponent<scriptComponentType>(selectedEntity)) {
				auto& scriptComponent = componentFactory.getComponentData<scriptComponentType>(selectedEntity);
				curScript = scriptComponent.scriptName; // Update `curScript` to match the current entity
			}
			else {
				curScript.clear(); // Clear if no script is associated with this entity
			}
		}

		const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& scriptClassMap = scriptEngineType::getInstance().getEntityClassesMap();
		//Selction for script
		if (ImGui::BeginCombo("Script", curScript.empty() ? "Select Script" : curScript.c_str())) {
			std::for_each(std::begin(scriptClassMap), std::end(scriptClassMap), [this](const std::pair<const std::string, std::unique_ptr<scriptClassType>>& scriptClass) {
				bool isSelected = !curScript.empty();
				if (ImGui::Selectable(scriptClass.first.c_str(), isSelected)) {
					curScript = scriptClass.first;
					if (selectedEntity != NO_ENTITY) {
						currentContext.getEditorContext().reloadScript = true;
						scriptComponentType scriptComponent{};
						scriptComponent.scriptName = scriptClass.first;
						scriptComponent.referencedEntity = std::vector<entityType>();
						componentFactory.setComponent<scriptComponentType>(selectedEntity, scriptComponent);
					}
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
				});
			ImGui::EndCombo();
		}
		
		static std::string curRefEntity{};
		static entityType curRefEntityID{ NO_ENTITY };
		static std::string curNewRefEntity{};
		static entityType curNewRefEntityID{ NO_ENTITY };
		if (componentFactory.hasComponent<scriptComponentType>(selectedEntity)) {
			const std::vector<entityType>& referencedEntityList = componentFactory.getComponentData<scriptComponentType>(selectedEntity).referencedEntity;
			if (ImGui::BeginCombo("Ref Entity", curRefEntity.empty() ? "Select Ref Entity" : curRefEntity.c_str(), ImGuiComboFlags_WidthFitPreview)) {
				std::for_each(std::begin(referencedEntityList), std::end(referencedEntityList), [](const entityType& entity) {
					bool isSelected = !curRefEntity.empty();
					if (ImGui::Selectable(std::to_string(entity).c_str(), isSelected)) {
						curRefEntity = std::to_string(entity);
						curRefEntityID = entity;
					}
					});
				ImGui::EndCombo();
			}
			ImGui::SameLine();

			if (ImGui::Button("Remove Ref")) {
				std::vector<entityType> newRefEntity(referencedEntityList.end() - referencedEntityList.begin());
				std::vector<entityType>::const_iterator end = std::copy_if(referencedEntityList.begin(), referencedEntityList.end(), newRefEntity.begin(), [](const entityType& ID) {return ID != curRefEntityID; });
				newRefEntity.resize(end - newRefEntity.begin());
				scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(selectedEntity).scriptName, std::move(newRefEntity) };
				componentFactory.setComponent<scriptComponentType>(selectedEntity, std::move(newComponent));
				curRefEntity = "";
				curRefEntityID = NO_ENTITY;
				currentContext.getEditorContext().reloadScript = true;
			}

			if (ImGui::BeginCombo("Existing Entity", curNewRefEntity.empty() ? "Select New Ref Entity" : curNewRefEntity.c_str(), ImGuiComboFlags_WidthFitPreview)) {
				for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
					bool isSelected = !curNewRefEntity.empty();
					if (componentFactory.entityIsActive(i)) {
						if (ImGui::Selectable(std::to_string(i).c_str(), isSelected)) {
							curNewRefEntity = std::to_string(i);
							curNewRefEntityID = i;
						}
					}
					
				}
				ImGui::EndCombo();
			}
			ImGui::SameLine();

			if (ImGui::Button("Add Ref")) {
				if (std::find(std::begin(referencedEntityList), std::end(referencedEntityList), curNewRefEntityID) == referencedEntityList.end()) {
					std::vector<entityType> newRefEntity(referencedEntityList.end() - referencedEntityList.begin());
					std::copy(std::begin(referencedEntityList), std::end(referencedEntityList), std::begin(newRefEntity));
					newRefEntity.emplace_back(curNewRefEntityID);
					scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(selectedEntity).scriptName, std::move(newRefEntity) };
					componentFactory.setComponent<scriptComponentType>(selectedEntity, std::move(newComponent));
					curNewRefEntity = "";
					curNewRefEntityID = NO_ENTITY;
					currentContext.getEditorContext().reloadScript = true;
				}
			}
		}

		
		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
		ImGui::Checkbox("is Grid?", &checkBox);

		if (checkBox && selectedEntity != NO_ENTITY) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);


		}
		else if (!checkBox && selectedEntity != NO_ENTITY) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
		}
		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;

		// Create the ImGui Combo dropdown list
		if (selectedEntity) {
			currItemIndex = static_cast<int>(selectedEntity);
		}
		if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(selectedEntity)).c_str() : currItemIndex == -2? "Background" : "Select Object")) {
			if (ImGui::Selectable("Background", true)) {
				currItemIndex = -2;
				selectedEntity = NO_ENTITY;
				ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				for (int i = 0; i < 3; i++) {
					color[i] = bg[i];
				}
			}
			else {
				for (int i = 0; i < entitiesArr.size(); i++) {
					bool isSelected = (currItemIndex == entitiesArr[i]);
					if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
						currItemIndex = static_cast<int>(entitiesArr[i]);  // Update the selected item
						selectedEntity = entitiesArr[i];  // Save the selected item
				
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					}

					 //itemSelected = true;
				}
			}
			

			ImGui::EndCombo();
		}

			//componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
		gui::end();

		
		gui::begin("File Space");
		///////////////////////////////////////////////////////////////////////////////////
		//!!!!!TO SERENE: PLEASE MOVE THE BUTTON BELOW TO SOMEWHERE SUITABLE, IDK HOW!!!!!
		//! NAH - SERENE

		if (ImGui::Button("Play")) {
			if (currentContext.getSceneContext().currState() == testSceneStateType::kStop) {
				componentFactory.serializeAllEntity("buffer");
			}
			currentContext.getSceneContext().setState(testSceneStateType::kPlay);
		}
		ImGui::SameLine();
		if (ImGui::Button("Pause")) currentContext.getSceneContext().setState(testSceneStateType::kPause);
		ImGui::SameLine();
		if (ImGui::Button("Stop")) {
			currentContext.getSceneContext().setState(testSceneStateType::kStop);
			for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
				if (componentFactory.getEntityCount() == 0) {
					break;
				}
				if (componentFactory.entityIsActive(i)) {
					componentFactory.removeEntity(i);
				}
			}
			componentFactory.deserializeAllEntity("../Extern/Assets/Scene/buffer.json");
			entitiesArr.clear();
			selectedEntity = NO_ENTITY;
		}
		/////////////////////////////////////////////////////////////////////////////////////
		gui::end();
		gui::begin("Debugging Window");
		ImGui::BeginChild("scrolling");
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

		for (std::string singular_string : ent.getStrings()) {
			str += singular_string;
		}

		pngDebug::output(str, 0, 255, 255);
		str = "";

		pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();


		for (std::string string2 : debug.getStrings()) {
			str += "\n";
			str += string2;
			//str += "\n";
		}




		pngDebug::output(str, 255, 100, 255);
		ImGui::EndChild();
		/////////////////////////// FPS DEBUG END //////////////////////////////
		/* ImGui Mouse Cursor Output Delete */
		if (debug.getStrings().size() > 10) {
			debug.deleteOutput(0);
		}

		//Cache imgui menu dimensions (for camera as of now). If resized, recalculate
		if (recalculate) {
			recalculate = false;
		}
		// update physics system
		signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
		//signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);

		//phySystemInstance.update();

		glfwPollEvents();

		systemManager.update();
	

		gui::end();

		gui::render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		if (currentContext.getEditorContext().reloadIndex == true) {
			selectedEntity = NO_ENTITY;
			currItemIndex = NO_ENTITY;
			currentContext.getEditorContext().reloadIndex = false;
		}
		/* End of ImGui code chunk*/

		


	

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
		gui::unload();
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
