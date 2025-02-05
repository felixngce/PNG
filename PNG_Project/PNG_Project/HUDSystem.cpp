/* Start Header
*****************************************************************/
/*!
\file   HUDSystem.cpp
\author Soo En Serene, s.enserene, 2301500
		Yu XiaoTing, xiaoting.yu, 2301512
		Tay Hui Shi Sherrayne Chloe, tay.h, 2301535
\par    s.enserene@digipen.edu
		xiaoting.yu@digipen.edu
		tay.h@digipen.edu
\date   Sept 21, 2024
\brief  This file defines functions for HUD system.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "HUDSystem.h"
#include "Engine.h"
#include "Debug.h"
#include "GuiFile.h"
#include "HUDSystem.h"
#include "ScriptEngine.h"
#include "DragAndDrop.h"
#include "iostream"

namespace png
{
	//const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	const size_t NO_ENTITY = 5001; // or any other value that represents "none"
	float bg[3];
	entityType HUDSystem::selectedEntity = NO_ENTITY;


	//std::string MatrixTests;
	//std::string VectorTests;
	static std::vector<std::size_t> entitiesArr{};
	static std::vector<prefabIDType> prefabArr{};

	char globalText[256];
	float globalTextSizeX = 0.05f;
	float globalTextSizeY = 0.1f;
	float globalRed = 0.0f;
	float globalGreen = 1.0f;
	float globalBlue = 0.0f;
	float globalAlpha = 0.8f;
	float globalX = -0.99f;
	float globalY = 0.1f;


	ImVec2 engineType::windowPos{ 0,0 };
	ImVec2 engineType::windowSize{ 0,0 };
	static float cachedCamInputWidth = 0.0f; // Cache for input width
	static bool recalculate = true;       // Trigger recalculation

	static bool deletionTrigger = false;
	static std::string itemToDelete;
	static bool popupOpened = false; // Track whether the popup was already opened
	// Global variable to track popup state
	bool showUnhandledAssetPopup = false;
	std::string unhandledAssetName;


	static int item_current = 0;  // Set to default font index (0 for the first font)
	int fontSize = 48;
	const char* fontPaths[] = {
		"../Extern/Assets/Font/BrawlerRegular.ttf",
		 "../Extern/Assets/Font/OpenSans-Regular.ttf",
		  "../Extern/Assets/Font/OpenSans-Bold.ttf",
		 "../Extern/Assets/Font/Libra.ttf"
	};
	////const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	//const size_t NO_ENTITY = 5001; // or any other value that represents "none"
	////float bg[3];
	////entityType HUDSystem::selectedEntity = NO_ENTITY;
	////Camera HUDSystem::camera{ 0.f,0.f, glm::vec3(0.0f,0.0f,10.0f) };

	////std::string MatrixTests;
	////std::string VectorTests;
	//static std::vector<std::size_t> entitiesArr{};
	//static std::vector<prefabIDType> prefabArr{};
	////char globalText[256];
	////ImVec2 HUDSystem::windowPos{ 0,0 };
	////ImVec2 HUDSystem::windowSize{ 0,0 };
	//static float cachedCamInputWidth = 0.0f; // Cache for input width
	//static bool recalculate = true;       // Trigger recalculation


	void HUDSystem::initialize(GLFWwindow* window) {
		//IMGUI_CHECKVERSION();
		//ImGui::CreateContext();
		//ImGui::StyleColorsDark();
//		sceneManager.loadScene("Main_Menu");


    
		/* ImGui Init */
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		//ImGui::StyleColorsLight();



		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		io.ConfigDebugIsDebuggerPresent = true;

		io.FontGlobalScale = 1.0f;
		gui::styles();


		ImGui_ImplGlfw_InitForOpenGL(window, true);
		ImGui_ImplOpenGL3_Init("#version 450");
		//sceneManager.loadScene("Main_Menu");


	}
	int HUDSystem::countFilesInPath(const std::filesystem::path& directoryPath) {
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
	bool HUDSystem::Update(GLFWwindow* window, Camera& camera) {
		static size_t initialAudioCount{};
		static size_t initialTextureCount{};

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

		// Temporary buffer for renaming object
		static char renameBuffer[128] = ""; // buffer for renaming
		static int draggingIndex = -1;		// variable for drag and drop reordering
		static int renamingIndex = -1;		// to track the object being renamed
		static int newEntityID = 0;         // ID counter for new objects

		assetsManager.getFMODSystem();

		static std::unordered_map<std::string, audioType> audioBGMMap{};
		static std::unordered_map<std::string, textureType> textureMap{};
		static std::vector<std::string> objectNames;
		static std::unordered_map<entityType, std::string> objectNameMap{};

		auto audioMap = assetsManager.getAllAssets<audioType>();
		auto textMap = assetsManager.getAllAssets<textureType>();
		initialAudioCount = countFilesInPath("../Extern/Assets/Audio/BGM") + countFilesInPath("../Extern/Assets/Audio/SFX");
		initialTextureCount = countFilesInPath("../Extern/Assets/Sprites");

		if (initialAudioCount != assetsManager.getAssetCount<audioType>()) {
			assetsManager.deleteAllAudioAssets();
			assetsManager.loadAllAssets<audioType>();
			//UPDATE
			audioSFXCount = 0;
			audioBGMCount = 0;
			audioKeys.clear();
			audioBGMMap.clear();
			audioMap = assetsManager.getAllAssets<audioType>();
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
			selectedSFXAudio = NO_ENTITY;
			selectedBGMAudio = NO_ENTITY;
		}
		//!! NEED TO CHANGE THE ASSET COUNTER TO READ .ico extension
		if (initialTextureCount != assetsManager.getAssetCount<textureType>() + 1) {
			assetsManager.deleteAllTextureAssets();
			assetsManager.loadAllAssets<textureType>();
			// Recalculate the texture count after reloading
			initialTextureCount = assetsManager.getAssetCount<textureType>();

			// UPDATE
			texCount = 0;
			texKeys.clear();
			textureMap.clear();
			textMap = assetsManager.getAllAssets<textureType>();

			std::cout << "text map: " << textMap.size() << '\n';
			for (std::unordered_map<std::string, textureType>::iterator i = textMap.begin(); i != textMap.end() && (texCount) < assetsManager.getAssetCount<textureType>(); ++i) {
				textureMap.insert({ i->first, i->second });
				texKeys.emplace_back(i->first);
				texCount++;
				std::cout << "text count: " << texCount << '\n';
				//add texture map
			}
			selectedTex = NO_ENTITY;
		}
		
		glfwMakeContextCurrent(window);
		/*glClearColor(bg[0], bg[1], bg[2], 1.f);
		glClear(GL_COLOR_BUFFER_BIT);*/
		static bool hasBeenPaused = false;
		/*
		//ALT TAB
		if (!inputLogicSystemType::isFocused(window)) {
			glfwIconifyWindow(window);
			if (currentContext.getSceneContext().currState() == testSceneStateType::kPlay) {
				currentContext.getSceneContext().setState(testSceneStateType::kPause);
				systemManager.pauseAllChannels();
				hasBeenPaused = true;

			}

		}
		else {
			if (currentContext.getSceneContext().currState() == testSceneStateType::kPlay) {

				systemManager.unpauseAllChannels();

			}
			else if (hasBeenPaused) {
				currentContext.getSceneContext().setState(testSceneStateType::kPlay);
				systemManager.unpauseAllChannels();
				hasBeenPaused = false;
			}
		}
		*/

		/* -------------------------------------------start of audio FMOD code -------------------------------------------*/


		//std::string audioFilePath = "../Extern/Assets/Mini-Level-Starting-Breath_1.wav";



		/*------------------------------------------- end of audio FMOD code ------------------------------------*/


		/* -------------------------------------------start of scene manager code -------------------------------------------*/

		//TEMPORARY FOR PRTOTOTYPE
		//if (InputHandler::playTransitionAudio == true) {
		//	systemManager.playAudio("Meaning_BGM-1_Loop_A_120bpm");
		//	InputHandler::playTransitionAudio = false;
		//}


		/*if (InputHandler::faded == true) {
			sceneManager.changeScene("Game_Libra_01");
			objectNames.clear();
			InputHandler::faded = false;
		}*/
		/*------------------------------------------- end of scene manager code ------------------------------------*/

		gui::load();

		ImGui::Begin("Dockspace", nullptr, (ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize));
		ImVec2 availableSize = currentContext.getEditorContext().getAvailableSize();
		ImVec2 screenPos = currentContext.getEditorContext().getWindowPosition();

		// Query the framebuffer size
		GLint viewport[4];
		glGetIntegerv(GL_VIEWPORT, viewport);
		availableSize = ImVec2(viewport[2] / 2.f, viewport[3] / 2.f);
#ifdef ENABLE_EDITOR
		InputHandler::isMouseInScreen(screenPos, availableSize); // Update scene mouse position
#else
		InputHandler::isMouseInScreen(window); // Update scene mouse position
#endif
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
		if (ImGui::BeginDragDropTarget()) {
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ASSET_TO_DOCKSPACE")) {
				std::string droppedFile = (const char*)payload->Data;  // Get file path
				std::cout << "dropped file name: " << droppedFile << std::endl;
				if (droppedFile.find("Sprites") != std::string::npos) {
					std::string fileNameTexture = droppedFile.substr(droppedFile.find_last_of("\\") + 1);
					fileNameTexture = fileNameTexture.substr(0, fileNameTexture.find_last_of("."));
					std::cout << "im a sprite" << std::endl;
					componentFactory.addTextureEntity(fileNameTexture);
					std::cout << "object added" << std::endl;
					pngDebug::output("Object Added");
					objectNames.clear();
				}

				else if (droppedFile.find("Scene") != std::string::npos) {
					std::string fileNameScene = droppedFile.substr(droppedFile.find_last_of("\\") + 1);
					
					std::cout << "Loading Scene: " << droppedFile << std::endl;
					entitiesArr.clear();
					objectNames.clear();
					componentFactory.deserializeAllEntity(droppedFile);
					std::cout << "Scene Loaded: " << droppedFile << std::endl; 
					/*std::string fileNameScene = droppedFile.substr(0, droppedFile.find_last_of("\\"));
					std::cout << "Scene Loaded: " << fileNameScene << std::endl;

					sceneManager.changeScene(fileNameScene);*/
				}
				
				else if (droppedFile.find("Prefab") != std::string::npos) {
					std::string fileNameScene = droppedFile.substr(droppedFile.find_last_of("\\") + 1);
					fileNameScene = fileNameScene.substr(0, fileNameScene.find_last_of("."));
					std::cout << "fileNameScene: " << fileNameScene << std::endl;
					std::cout << "Instantiating Prefab: " << fileNameScene << std::endl;
					int newEntityID = static_cast<int>(entitiesArr.size());
					entitiesArr.push_back(newEntityID);

					std::string newObjectName = "GameObject" + std::to_string(newEntityID);
					objectNames.push_back(newObjectName);

					nameComponentType nameComponent;
					nameComponent.name = newObjectName;
					componentFactory.setComponent<nameComponentType>(newEntityID, nameComponent);

					//componentFactory.loadPrefab(fileNameScene);
					std::cout << "Prefab Instantiated: " << newObjectName << " from " << fileNameScene << std::endl;
				}
				else {
					std::string fileNameScene = droppedFile.substr(droppedFile.find_last_of("\\") + 1);
					std::cout << "Unhandled asset type: " << fileNameScene << std::endl;
					// Set the popup state
					unhandledAssetName = fileNameScene;
					showUnhandledAssetPopup = true;
				}
				
			}
			
			ImGui::EndDragDropTarget();
		}
		if (showUnhandledAssetPopup) {
			ImGui::OpenPopup("Unhandled Asset Type");
		}

		if (ImGui::BeginPopupModal("Unhandled Asset Type", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
			ImGui::Text("Drag and dropping of asset type is not supported:\n%s", unhandledAssetName.c_str());
			ImGui::Separator();

			if (ImGui::Button("OK", ImVec2(120, 0))) {
				showUnhandledAssetPopup = false;
				ImGui::CloseCurrentPopup();
			}

			ImGui::EndPopup();
		}


		gui::end();
		//ImGui::PopStyleVar(1); // Restore previous style


		//ImGui Start, all codes and system calls should be between this and 
		// the gui::end to output to the gui debugging window


		gui::beginWMenu("Tabs");
		char buf[64];
		std::string sceneName = sceneManager.getCurrentScene();
		strncpy_s(buf, sizeof(buf), sceneName.c_str(), _TRUNCATE);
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

		ImGui::SeparatorText("Run");
		///////////////////////////////////////////////////////////////////////////////////
		if (ImGui::Button("Play")) {
			if (currentContext.getSceneContext().currState() == testSceneStateType::kStop) {
				componentFactory.serializeAllEntity("buffer");
				objectNames.clear();
				entitiesArr.clear();
			}

			currentContext.getSceneContext().setState(testSceneStateType::kPlay);
			HUDSystem::selectedEntity = NO_ENTITY;
			systemManager.unpauseAllChannels();
		}
		ImGui::SameLine();
		if (ImGui::Button("Pause")) {
			currentContext.getSceneContext().setState(testSceneStateType::kPause);
			systemManager.pauseAllChannels();
		}
		ImGui::SameLine();
		if (ImGui::Button("Stop")) {
			entitiesArr.clear();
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
			currentContextType::getInstance().getEditorContext().reloadScript = true;
			currentContextType::getInstance().getEditorContext().reloadIndex = true;
			HUDSystem::selectedEntity = NO_ENTITY;
		}


		for (std::size_t i{}; entitiesArr.size() < componentFactory.getEntityCount() && i < componentFactory.getMaxEntity(); ++i) {
			//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
			if (std::count(entitiesArr.begin(), entitiesArr.end(), i) <= 0 && componentFactory.entityIsActive(i)) {
				//(componentFactory.isEntity(i))
				entityCount++;
				entitiesArr.emplace_back(i);



			}


			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}
		for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i) {
			prefabArr.emplace_back(i);
		}
		/////////////////////////////////////////////////////////////////////////////////////

		/////// object hierachy and layering /////////
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12.0f, 12.0f)); // Custom spacing
															// default is 8.0f, 4.0f

		//ImGui::SeparatorText("Change Object Name:");

		// rename!!
		//if (ImGui::InputText("##Rename", renameBuffer, sizeof(renameBuffer))) {
		//	//objectNameManager.set(entityID, std::string(renameBuffer)); // Update name in custom manager 
		//	// if selected Entity != NO_ENTITY. dnt rename
		//	// size of object name > selected entity
		//	if (selectedEntity != NO_ENTITY && objectNames.size() > selectedEntity) {
		//		objectNames[selectedEntity] = renameBuffer;
		//		std::string name = renameBuffer;
		//		nameComponentType nameComponent;
		//		nameComponent.name = name;

		//		componentFactory.setComponent<nameComponentType>(selectedEntity, nameComponent);
		//	}
		//}

		// rename
		//if (ImGui::InputText("##Rename", renameBuffer, sizeof(renameBuffer))) {
		//	if (selectedEntity != NO_ENTITY && selectedEntity >= 0 && selectedEntity < objectNames.size()) {
		//		objectNames[selectedEntity] = renameBuffer;

		//		// Update the component system
		//		nameComponentType nameComponent;
		//		nameComponent.name = std::string(renameBuffer);
		//		componentFactory.setComponent<nameComponentType>(selectedEntity, nameComponent);

		//	}
		//}
		
		ImGui::SeparatorText("Object Layer");

		// Ensure objectNames matches entitiesArr size
		// so we can add object
		
 		for (int l = 0; objectNames.size() < entitiesArr.size() ; l++) {
			if (componentFactory.entityIsActive(l)) {
				if (componentFactory.hasComponent<nameComponentType>(l)) {
					std::string h = componentFactory.getComponentData<nameComponentType>(l).name;
					objectNames.push_back(h);
				}
				else {
					objectNames.push_back("Unknown" + std::to_string(l));
				}
			}
		}
		

		// Create the object list
		/*if (selectedEntity) {
			currItemIndex = static_cast<int>(selectedEntity);
		}*/

		if (HUDSystem::selectedEntity) {
			currItemIndex = static_cast<int>(HUDSystem::selectedEntity);
		}

		// Display the "Background" option
		if (ImGui::Selectable("Background", currItemIndex == -2)) {
			currItemIndex = -2;
			selectedEntity = NO_ENTITY;
			for (int i = 0; i < 3; i++) {
				color[i] = bg[i];
			}
		}


		// Display the list of entities
		std::string objectsName = "GameObject"; // string name
		if (objectNames.empty()) {
			for (int i = 0; i < entitiesArr.size(); i++) {
				objectNames.push_back(objectsName + std::to_string(entitiesArr[i]));
				std::string name = objectNames[i];
				nameComponentType nameComponent;
				nameComponent.name = name;
				componentFactory.setComponent<nameComponentType>(i, nameComponent);
			}
		}
		
		for (int i = 0; i < entitiesArr.size(); i++) {
			ImGui::PushID(i);
			bool isSelected = (currItemIndex == entitiesArr[i]);
			
			// display entity name
			if (ImGui::Selectable((objectNames[i]).c_str(), isSelected)) {
				currItemIndex = static_cast<int>(entitiesArr[i]);  // Update the selected item
				selectedEntity = entitiesArr[i];  // Save the selected item
			}

			// Handle drag-and-drop reordering
			if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
				draggingIndex = i; // Start dragging this item

				// Provide drag payload (index of the dragged object)
				ImGui::SetDragDropPayload("ENTITY_REORDER", &i, sizeof(int));

				// Visual feedback during drag
				ImGui::Text(("Dragging: " + objectNames[i]).c_str());
				ImGui::EndDragDropSource();
			}

			if (ImGui::BeginDragDropTarget()) {
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ENTITY_REORDER")) {
					int sourceIndex = *(const int*)payload->Data;

					// Swap the objects in the array
					//std::swap(entitiesArr[sourceIndex], entitiesArr[i]);
					std::swap(objectNames[sourceIndex], objectNames[i]);

					// Update selection index if necessary

					if (selectedEntity == entitiesArr[sourceIndex]) {
						selectedEntity = entitiesArr[i]; // Update to the new position of the swapped entity
					}
					/*else if (selectedEntity == entitiesArr[i]) {
						selectedEntity = entitiesArr[sourceIndex];
					}*/

					draggingIndex = -1; // Reset dragging state
				}
				ImGui::EndDragDropTarget();
			}

			// Rename functionality
			//ImGui::SameLine();
			//if (renamingIndex == i) {
			//	// Input text for renaming
			//	ImGui::InputText("##Rename", renameBuffer, IM_ARRAYSIZE(renameBuffer));
			//	ImGui::SameLine();

			//	// Button to confirm renaming
			//	if (ImGui::Button("Rename")) {
			//		objectNames[i] = std::string(renameBuffer); // Update the object's name
			//		renamingIndex = -1;                        // Exit rename mode
			//	}

			//	ImGui::SameLine();

			//	// Cancel button
			//	if (ImGui::Button("Cancel")) {
			//		renamingIndex = -1; // Exit rename mode
			//	}
			//}
			//else {
			//	// Button to start renaming
			//	if (ImGui::Button("Edit")) {
			//		renamingIndex = i; // Enter rename mode for this item
			//		strncpy_s(renameBuffer, objectNames[i].c_str(), sizeof(renameBuffer)); // Copy current name into buffer
			//		renameBuffer[sizeof(renameBuffer) - 1] = '\0'; // Ensure null termination
			//	}
			//}

			ImGui::PopID();


		}
		


		ImGui::PopStyleVar(); // Restore original spacing

		////////////////////////////////////////////////////////////////////
		gui::end();
		////////////////////////////////////////////////////////////////////////////////////
		gui::begin("Text");
		gui::contentBrowserPanel s1; // Create an instance of the contentBrowserPanel
		if (!s1.getCurrSceneName().empty()) {
			strncpy_s(buf, sizeof(buf), s1.getCurrSceneName().c_str(), _TRUNCATE); // Safely copy and truncate if necessary
		}
		buf[sizeof(buf) - 1] = '\0'; // Ensure null-termination

		ImGui::InputFloat("X-Axis Position", &globalX, 0.005f, 1.0f, "% .3f");
		ImGui::InputFloat("Y-Axis Position", &globalY, 0.005f, 1.0f, "% .3f");

		//ImGui::InputInt("X-Axis Position", )

		if (ImGui::Button("Size +")) {
			globalTextSizeX = globalTextSizeX + 0.005f;
			globalTextSizeY = globalTextSizeY + 0.01f;
		}
		if (ImGui::Button("Size -")) {
			globalTextSizeX = globalTextSizeX - 0.005f;
			globalTextSizeY = globalTextSizeY - 0.01f;
		}
		static bool check = true;
		ImGui::InputFloat("X-Axis Scaling", &globalTextSizeX, 0.005f, 1.0f, "% .3f");
		ImGui::InputFloat("Y-Axis Scaling", &globalTextSizeY, 0.01f, 1.0f, "% .3f");
		if (ImGui::Checkbox("Scale Together", &check)) {
			// IDK PLEASE THINK OF A SOLUTION ASAP ON HOW TO MAKE  X N Y SYNC

		}

		if (ImGui::Button("BOLD")) {
			globalAlpha = 1.0f;
		}
		if (ImGui::Button("UNBOLD")) {
			globalAlpha = 0.5f;
		}

		static float col2[4] = { globalRed, globalGreen, globalBlue, globalAlpha };
		ImGui::ColorEdit4("color 2", col2);

		ImGui::InputFloat("Red", &globalRed, 0.0f, 255.0f, "% 0.3f");
		ImGui::InputFloat("Green", &globalGreen, 0.0f, 255.f, "% 0.3f");
		ImGui::InputFloat("Blue", &globalBlue, 0.0f, 255.0f, "% 0.3f");
		ImGui::InputFloat("Alpha", &globalAlpha, 0.0f, 255.0f, "% 0.3f");

gui::end();

		gui::begin("Audio");
		//const std::vector<float> vol{};
		/*ImVec2 vol;
		ImGui::BeginListBox("Audio", vol);
		ImGui::EndListBox();*/
		//const std::unordered_map<std::string, audioType>& assetsManager.getAllAssets<audioType>();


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


		/*Start Assets Explorer Here*/
		//static gui::contentBrowserPanel s;
		//s.gui::contentBrowserPanel::fileExplorer(componentFactory, eventManager);
			/*Start Assets Explorer Here*/
	/*static gui::contentBrowserPanel s;
	s.gui::contentBrowserPanel::fileExplorer(componentFactory, eventManager);*/
		ImGui::Begin("Assets Explorer", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
		//ImGui::Begin("Assets Explorer", 0);
		static std::filesystem::path assetsPath = "../Extern/Assets";
		static std::filesystem::path mCurrentDirectory = "../Extern/Assets";


		// Process dropped files
		if (!png::DragAndDrop::getDroppedFiles().empty()) {
			std::cout << "Processing dropped files...\n";
			png::DragAndDrop::processDroppedFiles(assetsPath.string());
			/*
			// Refresh entities array if needed
			for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
				if (componentFactory.entityIsActive(i)) {
					entitiesArr.emplace_back(i);
				}
			}*/
			std::cout << "Assets refreshed.\n";
		}
		if (mCurrentDirectory != std::filesystem::path(assetsPath)) {
			if (ImGui::Button("<-")) {
				mCurrentDirectory = mCurrentDirectory.parent_path();
			}
		}

		for (auto& directoryEntry : std::filesystem::directory_iterator(mCurrentDirectory)) {
			const auto path = directoryEntry.path();
			auto relativePath = std::filesystem::relative(path, assetsPath); // assetsPath/path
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
						
						//componentFactory.removeEntity(HUDSystem::selectedEntity);
						//pngDebug::output("All Objects Deleted");
						entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
						png::currentContextType::getInstance().getEditorContext().reloadIndex = true;
						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						objectNames.clear();

						//double sleepTime = (fpsControl.getElapsedTime() - fpsControl.getCurrentTime()) / 2;
						//std::this_thread::sleep_for(std::chrono::duration<double>(1));
						//InputHandler::fade = true;
						
						
						/*for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
							if (componentFactory.getEntityCount() == 0) {
								break;
							}
							if (componentFactory.entityIsActive(i)) {
								componentFactory.removeEntity(i);
							}
						}
						componentFactory.deserializeAllEntity("../Extern/Assets/Scene/" + relativePathString.substr(relativePathString.find_last_of("\\") + 1));*/
						
						
						std::string fileName = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						size_t dotPosition = fileName.find_last_of('.');

						// Remove the extension if a dot is found
						if (dotPosition != std::string::npos) {
							fileName = fileName.substr(0, dotPosition);
							std::string currSceneName = fileName;
							sceneManager.changeScene(currSceneName);
						}
						HUDSystem::selectedEntity = NO_ENTITY;
						entitiesArr.clear();
						objectNames.clear();
						//renderingSystemType::drawFadeInOut();
						//RenderBatch::DrawQuad({ 0, 0 }, { GLHelper::width, GLHelper::height }, { 255, 0, 0, 255 }, 0, 0, 0, GLHelper::width, 0, GLHelper::width, GLHelper::height, 0, GLHelper::height);

					}
					if (s == "Prefab") {
						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
						componentFactory.loadPrefab(relativePathString.substr(relativePathString.find_last_of("\\") + 1));

					}
					if (s == "Audio") {
						std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);

					}
				}
				// Enable drag-and-drop for assets
				if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
					std::string filePath = path.string();
					ImGui::SetDragDropPayload("ASSET_TO_DOCKSPACE", filePath.c_str(), filePath.size() + 1);

					ImGui::Text(("Dragging: " + relativePathString).c_str());
					ImGui::EndDragDropSource();
				}
				// Add a right-click context menu for files
				if (ImGui::BeginPopupContextItem(relativePathString.c_str())) {
	

					// Set up the delete action
					if (ImGui::MenuItem("Delete File")) {
						deletionTrigger = true;              // Trigger the confirmation
						itemToDelete = path.string();         // Save the file path
						ImGui::CloseCurrentPopup();           // Close the context menu
					}
					ImGui::EndPopup();
				}

				// Open the confirmation popup if triggered
				if (deletionTrigger && !popupOpened) {
					ImGui::OpenPopup("Confirm Deletion");
					popupOpened = true;
				}

				
				
			}
		}
		// Confirm Deletion Popup
		if (ImGui::BeginPopupModal("Confirm Deletion", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
			// Render the message only once per popup session
			std::string fileName = itemToDelete.substr(itemToDelete.find_last_of("\\") + 1);
			ImGui::Text("Are you sure you want to delete: %s?", fileName.c_str());

			// "Yes" button deletes the file
			if (ImGui::Button("Yes")) {
				try {
					std::filesystem::remove(itemToDelete);
					std::cout << "Deleted file: " << fileName << std::endl;
				}
				catch (const std::filesystem::filesystem_error& e) {
					std::cerr << "Error deleting file: " << e.what() << std::endl;
				}
				// Reset state after deletion
				deletionTrigger = false;
				popupOpened = false;

				ImGui::CloseCurrentPopup();
			}

			ImGui::SameLine();

			// "No" button cancels the operation
			if (ImGui::Button("No")) {
				// Reset state after cancellation
				deletionTrigger = false;
				popupOpened = false;

				ImGui::CloseCurrentPopup();
			}
			ImGui::EndPopup();
		}

		ImGui::End();
		/*End Assets Explorer Here*/





		//std::string objectName = "GameObject";
		// Load all texture assets for material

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
				//componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
				std::string audioName = audioBGMKeys[selectedBGMAudio];
				audioType currBGMAudio = assetsManager.getAsset<audioType>(audioName);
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
				//componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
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
				//componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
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
		//gui::begin("Prefabs");

		//static char prefabName[256] = "Prefab";
		////ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);

		//ImGui::InputTextWithHint("Prefab Name", "Required to add Prefabs", prefabName, 256);
		//if (ImGui::Button("Add Prefab")) {
		//	//Find first of inactive
		//	//for (std::size_t i{};i < maxEntity; ++i) {
		//		//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
		//		//if (componentFactory.getEntityStatus(i) == entityStatus::kInactive) {
		//	bool duplicate = false;
		//	std::string PrefabName{ prefabName };

		//	fileManagerType::getInstance().forEachFileInDirectory("../Extern/Assets/Prefab", [&duplicate, &PrefabName](const std::filesystem::directory_entry& file) {
		//		duplicate = file.path().stem().string() == PrefabName;
		//		});

		//	//for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i){
		//	////for (prefabInfoType item : prefabArrayRf) {
		//	//	if (componentFactory.getPrefabName(i) == PrefabName) {
		//	//		duplicate = true;
		//	//	}
		//	//}
		//	if (!duplicate && HUDSystem::selectedEntity!= NO_ENTITY) {
		//		componentFactory.savePrefab(HUDSystem::selectedEntity, PrefabName);
		//		////HUDSystem::selectedEntity = NO_ENTITY; //Deselect whatever object is selected rn;
		//		////CHANGE THE ENTITY VALUES
		//		//xformComponentType xform;
		//		//xform.scale.x = scale[0];
		//		//xform.scale.y = scale[1];
		//		//xform.rotation = rot[0];
		//		//positionComponentType posData;
		//		//posData.pos.x = pos[0];
		//		//posData.pos.y = pos[1];

		//		//colorComponentType clrData;
		//		//clrData.r = color[0];
		//		//clrData.g = color[1];
		//		//clrData.b = color[2];
		//		//clrData.a = color[3];
		//		///*May add texture to prefab in the future
		//		//selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
		//		//texItemIndex++;*/
		//		//boxCollider2DComponentType colliData;
		//		//colliData.isGrid = checkBox;
		//		//colliData.width = 1.0f;
		//		//colliData.height = 1.0f;

		//		////int i = prefabArrayRf.end() - prefabArrayRf.begin();
		//		////componentFactory.setComponent<xformComponentType>(i, xform);
		//		////componentFactory.setComponent<positionComponentType>(i, posData);
		//		////componentFactory.setComponent<colorComponentType>(i, clrData);
		//		////componentFactory.setComponent<boxCollider2DComponentType>(i, colliData);

		//		//componentFactory.setPrefabComponent<xformComponentType>(newPrefabID, xform);
		//		//componentFactory.setPrefabComponent<positionComponentType>(newPrefabID, posData);
		//		//componentFactory.setPrefabComponent<colorComponentType>(newPrefabID, clrData);
		//		//componentFactory.setPrefabComponent<boxCollider2DComponentType>(newPrefabID, colliData);
		//	}
		//	else {
		//		ImGui::Text("Duplicate Detected. Unable to add");
		//	}

		//}

		//gui::end();

		gui::begin("Inspector");


		ImGui::SeparatorText("Object");
		if (ImGui::Button("Add Game Object")) {
			componentFactory.addSquareEntity();
			pngDebug::output("Object Added");
			objectNames.clear();

		}
		if (ImGui::Button("Clone Game Object")) {
			//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, [](){}));
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				componentFactory.cloneEntity(HUDSystem::selectedEntity);
				pngDebug::output("Object Cloned");
			}
			else {
				pngDebug::output("Select a valid object!");
			}

		}

		// If DEL key is pressed, delete the selected entity
		if (InputHandler::deleteCurrEntity && (componentFactory.entityIsValid(HUDSystem::selectedEntity) && componentFactory.entityIsActive(HUDSystem::selectedEntity))) {
			componentFactory.removeEntity(HUDSystem::selectedEntity);
			entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), HUDSystem::selectedEntity));
			HUDSystem::selectedEntity = NO_ENTITY;

			InputHandler::deleteCurrEntity = false;
		}
		if (ImGui::Button("Delete Game Object")) {
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				//eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

				componentFactory.removeEntity(HUDSystem::selectedEntity);
				pngDebug::output("Object Deleted");
				entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), HUDSystem::selectedEntity));
				HUDSystem::selectedEntity = NO_ENTITY;
				selectedTex = NO_ENTITY;
				texItemIndex = NO_ENTITY;
				currItemIndex = NO_ENTITY;
				objectNames.clear();
				//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

			}

		}

		if (ImGui::Button("Delete All Game Objects")) {
			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

			//componentFactory.removeEntity(HUDSystem::selectedEntity);
			pngDebug::output("All Objects Deleted");
			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
			HUDSystem::selectedEntity = NO_ENTITY;
			currItemIndex = NO_ENTITY;
			objectNames.clear();
			//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

		}

		ImGui::SeparatorText("Change Object Name");

		// rename!!
		//if (ImGui::InputText("##Rename", renameBuffer, sizeof(renameBuffer))) {
		//	//objectNameManager.set(entityID, std::string(renameBuffer)); // Update name in custom manager 
		//	// if selected Entity != NO_ENTITY. dnt rename
		//	// size of object name > selected entity
		//	if (selectedEntity != NO_ENTITY && objectNames.size() > selectedEntity) {
		//		objectNames[selectedEntity] = renameBuffer;
		//		std::string name = renameBuffer;
		//		nameComponentType nameComponent;
		//		nameComponent.name = name;

		//		componentFactory.setComponent<nameComponentType>(selectedEntity, nameComponent);
		//	}
		//}

		// rename
		if (ImGui::InputText("##Rename", renameBuffer, sizeof(renameBuffer))) {
			if (selectedEntity != NO_ENTITY && selectedEntity >= 0 && selectedEntity < objectNames.size()) {
				objectNames[selectedEntity] = renameBuffer;

				// Update the component system
				nameComponentType nameComponent;
				nameComponent.name = std::string(renameBuffer);
				componentFactory.setComponent<nameComponentType>(selectedEntity, nameComponent);

			}
		}

		if (HUDSystem::selectedEntity != NO_ENTITY && componentFactory.entityIsActive(selectedEntity)) {
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(HUDSystem::selectedEntity);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(HUDSystem::selectedEntity);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(HUDSystem::selectedEntity);
			textureComponentType texData = componentFactory.getComponentData<textureComponentType>(HUDSystem::selectedEntity);
			boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(HUDSystem::selectedEntity);
			spriteSheetComponentType spriteSheetData = componentFactory.getComponentData<spriteSheetComponentType>(HUDSystem::selectedEntity);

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

		ImGui::SeparatorText("Settings");


		/// <summary>
		/// COLOR PICKER FOR BACKGROUND & OBJECTS (IF TEXTURE COLOR IS MODIFIABLE)
		/// </summary>
		//ImGui::ColorPicker4("Color Picker", color);

		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				xformComponentType xformData;
				xformData.rotation = rot[0];
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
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

		if (posChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			positionComponentType posData;
			posData.pos.x = pos[0];
			posData.pos.y = pos[1];
			posData.layer = static_cast<std::size_t>(zComp);
			componentFactory.setComponent<positionComponentType>(HUDSystem::selectedEntity, posData);
		}

		if (zChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			positionComponentType posData;
			posData.pos.x = pos[0];
			posData.pos.y = pos[1];
			posData.layer = static_cast<std::size_t>(zComp);
			componentFactory.setComponent<positionComponentType>(HUDSystem::selectedEntity, posData);
		}



		/// <summary>
		/// SCALE, ROTATE & TRANSLATE SLIDERS OF TEXTURE/OBJECT
		/// </summary>
		ImGui::SeparatorText("Scale");
		bool scaleChanged = false;
		if (ImGui::InputFloat("###ScaleX", &scale[0], 0.5f, 0.5f, "%.2f")) {
			scaleChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##ScaleY", &scale[1], 0.5f, 0.5f, "%.2f")) {
			scaleChanged = true;
		}

		if (scaleChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			xformComponentType xformData;
			xformData.scale.x = scale[0];
			xformData.scale.y = scale[1];
			xformData.rotation = rot[0];
			componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
		}

		ImGui::PopItemWidth();

		if (HUDSystem::selectedEntity == NO_ENTITY) { //Change the color for background only when nothing is selected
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
			componentFactory.setComponent<colorComponentType>(HUDSystem::selectedEntity, clr);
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

		// Recalculate texItemIndex and selectedTex based on the current HUDSystem::selectedEntity
		if (HUDSystem::selectedEntity != NO_ENTITY) {
			if (componentFactory.hasComponent<textureComponentType>(HUDSystem::selectedEntity)) {
				auto& texComponent = componentFactory.getComponentData<textureComponentType>(HUDSystem::selectedEntity);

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

					if (HUDSystem::selectedEntity != NO_ENTITY) {
						componentFactory.setComponent<textureComponentType>(HUDSystem::selectedEntity, texComponentData);
					}
				}

				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
			}
			ImGui::EndCombo();
		}

		//Slider for alpha value
		float alpha = 1.f;
		if (HUDSystem::selectedEntity != NO_ENTITY) {
			colorComponentType colorComponent = componentFactory.getComponentData<colorComponentType>(HUDSystem::selectedEntity);
			alpha = colorComponent.a;
		}
		if (ImGui::SliderFloat("Alpha", &alpha, 0.0f, 1.0f, "%.3f")) {
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				colorComponentType colorComponent = componentFactory.getComponentData<colorComponentType>(HUDSystem::selectedEntity);
				colorComponent.a = alpha;
				componentFactory.setComponent<colorComponentType>(HUDSystem::selectedEntity, colorComponent);
			}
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

		if (ssRowsChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		}

		if (ssColumnsChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		}
		if (ssAnimationSpeed && HUDSystem::selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		}


		if (HUDSystem::selectedEntity != NO_ENTITY) {
			// Retrieve the script component of the selected entity
			if (componentFactory.hasComponent<scriptComponentType>(HUDSystem::selectedEntity)) {
				auto& scriptComponent = componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity);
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
					if (HUDSystem::selectedEntity != NO_ENTITY) {
						currentContext.getEditorContext().reloadScript = true;
						scriptComponentType scriptComponent{};
						scriptComponent.scriptName = scriptClass.first;
						scriptComponent.referencedEntity = std::vector<entityType>();
						componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, scriptComponent);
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
		if (componentFactory.hasComponent<scriptComponentType>(HUDSystem::selectedEntity)) {
			const std::vector<entityType>& referencedEntityList = componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity).referencedEntity;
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
				scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity).scriptName, std::move(newRefEntity) };
				componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, std::move(newComponent));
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
					scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity).scriptName, std::move(newRefEntity) };
					componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, std::move(newComponent));
					curNewRefEntity = "";
					curNewRefEntityID = NO_ENTITY;
					currentContext.getEditorContext().reloadScript = true;
				}
			}
		}


		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
		ImGui::Checkbox("is Grid?", &checkBox);
		//componentFactory.Component<nameComponentType>(selectedEntity, "Name");
		if (checkBox && HUDSystem::selectedEntity != NO_ENTITY) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);


		}
		else if (!checkBox && HUDSystem::selectedEntity != NO_ENTITY) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);
		}
		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;

		// Create the ImGui Combo dropdown list
		if (HUDSystem::selectedEntity) {
			currItemIndex = static_cast<int>(HUDSystem::selectedEntity);
		}
		/*
		if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(HUDSystem::selectedEntity)).c_str() : currItemIndex == -2 ? "Background" : "Select Object")) {
			if (ImGui::Selectable("Background", true)) {
				currItemIndex = -2;
				HUDSystem::selectedEntity = NO_ENTITY;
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
						HUDSystem::selectedEntity = entitiesArr[i];  // Save the selected item

					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					}

					//itemSelected = true;
				}
			}


			ImGui::EndCombo();
		}
		*/

		ImGui::InputTextWithHint("Text", "Add text here", globalText, 256);

		// Ensure the initial font is loaded before displaying the UI
		static bool isFontLoaded = false;
		if (!isFontLoaded) {
			if (FontRenderer::ReloadFont(fontPaths[item_current], fontSize, 27)) {
				isFontLoaded = true; // Mark font as loaded
			}
		}

		if (ImGui::Combo("Font Type", &item_current, fontPaths, IM_ARRAYSIZE(fontPaths))) {
			if (item_current >= 0 && item_current < IM_ARRAYSIZE(fontPaths)) {
				FontRenderer::ClearCache;  // Custom function to clear the previous font texture
				if (!FontRenderer::ReloadFont(fontPaths[item_current], fontSize, 27)) {
					std::cerr << "Failed to load font: " << fontPaths[item_current] << std::endl;
				}
			}
		}


		// CHANGING INTO SCRIPT
		static bool textColumnsChange = false;
		if (ImGui::Button("Create Text")) {
			//componentFactory.addEntity @SERENE HERE

			if (globalText != NULL || globalText != "") {
				textComponentType textComponentExample;
				textComponentExample.text = globalText;
				textComponentExample.ttf = fontPaths[item_current];
				//positionComponentType texpos
				//componentFactory.setComponent<textComponentType>(componentIDType::kText);


				textColumnsChange = true;
				componentFactory.addTextEntity(textComponentExample);
				objectNames.clear();
			}
		}

		//componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);
		gui::end();


		gui::begin("Debugging Window");
		ImGui::BeginChild("scrolling");
		//Possible code to use/ Reference. 
		//ImGui::DockSpaceOverViewport( 1, ImGui::Get
		// Viewport());// , ImGuiDockNodeFlags_PassthruCentralNode);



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
		double currentFPS = currentContext.getFPSControl().getCurrentFPS();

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
		if (currentContext.getEditorContext().reloadIndex == true) {
			HUDSystem::selectedEntity = NO_ENTITY;
			currItemIndex = NO_ENTITY;
			currentContext.getEditorContext().reloadIndex = false;
		}
		/* End of ImGui code chunk*/
		glClear(GL_COLOR_BUFFER_BIT);






		//GLint w{ GLHelper::width }, h{ GLHelper::height };
		////static GLint old_w{}, old_h{};
		////// update viewport settings in vps only if window's dimension change
		////if (w != old_w || h != old_h) {
		////	
		////	old_w = w;
		////	old_h = h;
		////}
		return true;
	}
//		static size_t initialAudioCount{};
//
//		static float sfxVol = 0.5;
//		static float masterSFXVol = 0.5;
//		static float masterBGMVol = 0.5;
//		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
//		//static std::vector<std::size_t> prefabArr;
//		static int selectedPrefab = NO_ENTITY;
//		static int prefabCount = 0;
//
//		static int entityCount = 0;
//		static int currItemIndex = NO_ENTITY;
//		static int texItemIndex = NO_ENTITY;
//		static std::string curScript = "";
//		static int audioBGMItemIndex = NO_ENTITY;
//		static int audioSFXItemIndex = NO_ENTITY;
//		/*End Assets Explorer Here*/
//
//		static std::vector<std::string> texKeys;
//		static std::vector<std::string> audioKeys;
//		static std::vector<std::string> audioBGMKeys;
//		static int texCount = 0;
//		static int audioSFXCount = 0;
//		static int audioBGMCount = 0;
//		static int selectedTex = 0;
//		static int selectedSFXAudio = 0;
//		static int selectedBGMAudio = 0;
//		//static int selectedPrefab = NO_ENTITY;
//		static bool checkBox = false;
//		static std::vector<float> extremeSizes = gui::getWindowSize();
//		//ImGuiSliderFlags s = 3;
//		static float scale[2] = { 0, 0 };
//		static float rot[1] = { 0 };
//		static float pos[2] = { 0 , 0 };
//		static float zComp{};
//		static float color[4] = { 0, 0, 0, 0 };
//
//		static size_t ssRowsVar = 0;
//		static size_t ssColumnsVar = 0;
//		static float animationSpeedVar{};
//		assetsManager.getFMODSystem();
//		static std::unordered_map<std::string, audioType> audioBGMMap{};
//
//		auto audioMap = assetsManager.getAllAssets<audioType>();
//		initialAudioCount = countFilesInPath("../Extern/Assets/Audio/BGM") + countFilesInPath("../Extern/Assets/Audio/SFX");
//
//		if (initialAudioCount != assetsManager.getAssetCount<audioType>()) {
//			assetsManager.deleteAllAudioAssets();
//			assetsManager.loadAllAssets<audioType>();
//			//UPDATE
//			audioSFXCount = 0;
//			audioBGMCount = 0;
//			audioKeys.clear();
//			audioBGMMap.clear();
//			audioMap = assetsManager.getAllAssets<audioType>();
//			for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end() && (audioSFXCount + audioBGMCount) < assetsManager.getAssetCount<audioType>(); ++i) {
//				audioKeys.emplace_back(i->first);
//				if ((i->second.type == audioType::SFX)) {
//					++audioSFXCount;
//				}
//				if ((i->second.type == audioType::BGM)) {
//					audioBGMMap.insert({ i->first, i->second });
//					audioBGMKeys.emplace_back(i->first);
//					++audioBGMCount;
//				}
//			}
//			selectedSFXAudio = NO_ENTITY;
//			selectedBGMAudio = NO_ENTITY;
//		}
//
//		glfwMakeContextCurrent(window);
//	
//		//glClearColor(bg[0], bg[1], bg[2], 1.f);
//		static bool hasBeenPaused = false;
//
//		//ALT TAB
//		if (!inputLogicSystemType::isFocused(window)) {
//			glfwIconifyWindow(window);
//			if (currentContext.getSceneContext().currState() == testSceneStateType::kPlay) {
//				currentContext.getSceneContext().setState(testSceneStateType::kPause);
//				systemManager.pauseAllChannels();
//				hasBeenPaused = true;
//
//			}
//
//		}
//		else {
//			if (currentContext.getSceneContext().currState() == testSceneStateType::kPlay) {
//
//				systemManager.unpauseAllChannels();
//
//			}
//			else if (hasBeenPaused) {
//				currentContext.getSceneContext().setState(testSceneStateType::kPlay);
//				systemManager.unpauseAllChannels();
//				hasBeenPaused = false;
//			}
//		}
//
//		/* -------------------------------------------start of audio FMOD code -------------------------------------------*/
//
//
//		//std::string audioFilePath = "../Extern/Assets/Mini-Level-Starting-Breath_1.wav";
//
//
//
//		/*------------------------------------------- end of audio FMOD code ------------------------------------*/
//
//
//		/* -------------------------------------------start of scene manager code -------------------------------------------*/
//
//		//TEMPORARY FOR PRTOTOTYPE
//		if (InputHandler::playTransitionAudio == true) {
//			systemManager.playAudio("Meaning_BGM-1_Loop_A_120bpm");
//			InputHandler::playTransitionAudio = false;
//		}
//
//
//		if (InputHandler::faded == true) {
//			sceneManager.changeScene("Game_Libra_01");
//			InputHandler::faded = false;
//		}
//		/*------------------------------------------- end of scene manager code ------------------------------------*/
//
//		gui::load();
//
//		ImGui::Begin("Dockspace", nullptr, (ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize));
//		ImVec2 availableSize = currentContext.getEditorContext().getAvailableSize();
//		ImVec2 screenPos = currentContext.getEditorContext().getWindowPosition();
//
//		// Query the framebuffer size
//		GLint viewport[4];
//		glGetIntegerv(GL_VIEWPORT, viewport);
//		availableSize = ImVec2(viewport[2] / 2.f, viewport[3] / 2.f);
//#ifdef ENABLE_EDITOR
//		InputHandler::isMouseInScreen(screenPos, availableSize); // Update scene mouse position
//#else
//		InputHandler::isMouseInScreen(window); // Update scene mouse position
//#endif
//		ImTextureID texID = (void*)(intptr_t)currentContext.getEditorContext().gameTextureID;
//
//		// Render the texture at the framebuffer's size
//		ImGui::Image(texID, availableSize);
//
//
//		// Check if mouse is in the screen, print the x and y coordinates
//
//		// Check if mouse is in the screen, print the x and y coordinates
//
//		//
//		if (InputHandler::isEntityDragging) {
//			InputHandler::getScenePosition(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
//			InputHandler::mouseDragOffset = ImVec2(static_cast<float>(InputHandler::mouseDragPressPosx - InputHandler::mousePrevPos.x), static_cast<float>(InputHandler::mouseDragPressPosy - (InputHandler::mousePrevPos.y)));
//			//std::cout << "\nPress x: " << InputHandler::mouseDragPressPosx << ", Press y: " << InputHandler::mouseDragPressPosy;
//			//std::cout << "\nOffset x: " << InputHandler::mouseDragOffset.x << ", Offset y: " << InputHandler::mouseDragOffset.y;
//			InputHandler::mouseDragOffset = { 0.0, 0.0 };
//		}
//		// Get the current mouse position
//		//double mousePosx;
//		//double mousePosy;
//		//InputHandler::getMousePosition(mousePosx, mousePosy);
//		//std::cout << "mousePosx = " << mousePosx << ", mousePosy = " << mousePosy;
//
//
//
//		gui::end();
//		//ImGui::PopStyleVar(1); // Restore previous style
//
//
//		//ImGui Start, all codes and system calls should be between this and 
//		// the gui::end to output to the gui debugging window
//
//
//		gui::beginWMenu("Tabs");
//		static char buf[64] = "Default";
//		if (ImGui::BeginMenuBar())
//		{
//			if (ImGui::BeginMenu("Menu"))
//			{
//				if (ImGui::MenuItem("Save As..", "DefaultScene")) {
//					componentFactory.serializeAllEntity(buf);
//				}
//				ImGui::EndMenu();
//			}
//			ImGui::EndMenuBar();
//
//		}
//		ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);
//
//		ImGui::Text("Default Filename will be ");
//		ImGui::Text("DefaultScene.json.");
//		ImGui::Text("File will be overwritten if an ");
//		ImGui::Text("existing file name is given.");
//
//		ImGui::SeparatorText("Run");
//		///////////////////////////////////////////////////////////////////////////////////
//		if (ImGui::Button("Play")) {
//			if (currentContext.getSceneContext().currState() == testSceneStateType::kStop) {
//				componentFactory.serializeAllEntity("buffer");
//			}
//
//			currentContext.getSceneContext().setState(testSceneStateType::kPlay);
//			selectedEntity = NO_ENTITY;
//			systemManager.unpauseAllChannels();
//		}
//		ImGui::SameLine();
//		if (ImGui::Button("Pause")) {
//			currentContext.getSceneContext().setState(testSceneStateType::kPause);
//			systemManager.pauseAllChannels();
//		}
//		ImGui::SameLine();
//		if (ImGui::Button("Stop")) {
//			currentContext.getSceneContext().setState(testSceneStateType::kStop);
//			for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
//				if (componentFactory.getEntityCount() == 0) {
//					break;
//				}
//				if (componentFactory.entityIsActive(i)) {
//					componentFactory.removeEntity(i);
//				}
//			}
//			componentFactory.deserializeAllEntity("../Extern/Assets/Scene/buffer.json");
//			selectedEntity = NO_ENTITY;
//		}
//		/////////////////////////////////////////////////////////////////////////////////////
//		gui::end();
//		gui::begin("Text");
//		gui::contentBrowserPanel s1; // Create an instance of the contentBrowserPanel
//		if (!s1.getCurrSceneName().empty()) {
//			strncpy_s(buf, sizeof(buf), s1.getCurrSceneName().c_str(), _TRUNCATE); // Safely copy and truncate if necessary
//		}
//		buf[sizeof(buf) - 1] = '\0'; // Ensure null-termination
//		ImGui::InputTextWithHint("Text", "Add text here", globalText, 256);
//		/*static bool add = false;
//		add = ImGui::Button("Add Text");*/
//		gui::end();
//		gui::begin("Audio");
//		//const std::vector<float> vol{};
//		/*ImVec2 vol;
//		ImGui::BeginListBox("Audio", vol);
//		ImGui::EndListBox();*/
//		//const std::unordered_map<std::string, audioType>& assetsManager.getAllAssets<audioType>();
//
//
//		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
//		//ImGui::DebugStartItemPicker();
//		//const std::vector<prefabInfoType> entitiesArr = componentFactory.factoryType::getPrefabArray();
//
//		//ImGui::Checkbox("Render Background", &setBackground);
//		//ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);
//
//		// if (ImGui::Button("Add Game Object")) {
//		// 	eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
//		// }
//		//std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);
//
//		//static std::vector<std::size_t> entitiesArr;
//		//System gets each entity's data based on matching signature
//
//		for (std::size_t i{}; entitiesArr.size() < componentFactory.getEntityCount() && i < componentFactory.getMaxEntity(); ++i) {
//			//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
//			if (std::count(entitiesArr.begin(), entitiesArr.end(), i) <= 0 && componentFactory.entityIsActive(i)) {
//				//(componentFactory.isEntity(i))
//				entityCount++;
//				entitiesArr.emplace_back(i);
//
//
//
//
//
//			}
//
//
//			if (entityCount == componentFactory.getEntityCount()) {
//				break;
//			}
//		}
//		for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i) {
//			prefabArr.emplace_back(i);
//		}
//
//		/*Start Assets Explorer Here*/
//		//static gui::contentBrowserPanel s;
//		//s.gui::contentBrowserPanel::fileExplorer(componentFactory, eventManager);
//			/*Start Assets Explorer Here*/
//	/*static gui::contentBrowserPanel s;
//	s.gui::contentBrowserPanel::fileExplorer(componentFactory, eventManager);*/
//		ImGui::Begin("Assets Explorer", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
//		//ImGui::Begin("Assets Explorer", 0);
//		static std::filesystem::path assetsPath = "../Extern/Assets";
//		static std::filesystem::path mCurrentDirectory = "../Extern/Assets";
//		if (mCurrentDirectory != std::filesystem::path(assetsPath)) {
//			if (ImGui::Button("<-")) {
//				mCurrentDirectory = mCurrentDirectory.parent_path();
//			}
//		}
//
//		for (auto& directoryEntry : std::filesystem::directory_iterator(mCurrentDirectory)) {
//			const auto path = directoryEntry.path();
//			auto relativePath = std::filesystem::relative(path, assetsPath); // assetsPath/path
//			std::string relativePathString = relativePath.string();
//			if (directoryEntry.is_directory()) {
//				if (ImGui::Button(relativePathString.c_str())) {
//
//					mCurrentDirectory /= path.filename();
//				}
//			}
//			else {
//				if (ImGui::Button(relativePathString.c_str())) {
//					std::string s = relativePathString.substr(0, relativePathString.find_first_of("\\"));
//
//
//
//					if (s == "Scene") {
//						for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
//							if (componentFactory.getEntityCount() == 0) {
//								break;
//							}
//							if (componentFactory.entityIsActive(i)) {
//								componentFactory.removeEntity(i);
//							}
//						}
//						//componentFactory.removeEntity(selectedEntity);
//						//pngDebug::output("All Objects Deleted");
//						entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
//						png::currentContextType::getInstance().getEditorContext().reloadIndex = true;
//						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
//
//						//double sleepTime = (fpsControl.getElapsedTime() - fpsControl.getCurrentTime()) / 2;
//						//std::this_thread::sleep_for(std::chrono::duration<double>(1));
//						//InputHandler::fade = true;
//
//						componentFactory.deserializeAllEntity("../Extern/Assets/Scene/" + relativePathString.substr(relativePathString.find_last_of("\\") + 1));
//						std::string fileName = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
//						size_t dotPosition = fileName.find_last_of('.');
//						//systemManager.renderingSystem->toggleFade();
//						//InputHandler::fade = false;
//
//						/*for (int i = 0; i < 10; i++) {
//						  systemManager.renderingSystem->drawFadeInOut();
//						}*/
//
//						// Remove the extension if a dot is found
//						if (dotPosition != std::string::npos) {
//							fileName = fileName.substr(0, dotPosition);
//							std::string currSceneName = fileName;
//						}
//						selectedEntity = NO_ENTITY;
//						entitiesArr.clear();
//						//renderingSystemType::drawFadeInOut();
//						//RenderBatch::DrawQuad({ 0, 0 }, { GLHelper::width, GLHelper::height }, { 255, 0, 0, 255 }, 0, 0, 0, GLHelper::width, 0, GLHelper::width, GLHelper::height, 0, GLHelper::height);
//
//					}
//					if (s == "Prefab") {
//						//relativePathString.substr(relativePathString.find_last_of("\\") + 1);
//						std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
//						componentFactory.loadPrefab(relativePathString.substr(relativePathString.find_last_of("\\") + 1));
//
//					}
//					if (s == "Audio") {
//						std::string test = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
//
//					}
//				}
//			}
//		}
//		ImGui::End();
//		/*End Assets Explorer Here*/
//
//
//
//
//
//		//std::string objectName = "GameObject";
//		// Load all texture assets for material
//
//		for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end() && (audioSFXCount + audioBGMCount) < assetsManager.getAssetCount<audioType>(); ++i) {
//			audioKeys.emplace_back(i->first);
//			if ((i->second.type == audioType::SFX)) {
//				++audioSFXCount;
//			}
//			if ((i->second.type == audioType::BGM)) {
//				audioBGMMap.insert({ i->first, i->second });
//				audioBGMKeys.emplace_back(i->first);
//				++audioBGMCount;
//			}
//		}
//
//
//		//Select fixed
//		if (ImGui::BeginCombo("BGM", ((audioBGMItemIndex >= 0) && (assetsManager.getAssetCount<audioType>() > 0) && selectedBGMAudio < (audioBGMCount) ? (audioBGMKeys[selectedBGMAudio]).c_str() : "Select BGM Audio"))) {
//			int ite = 0;
//			for (std::unordered_map<std::string, audioType>::iterator i = audioBGMMap.begin(); i != audioBGMMap.end(); ++i, ite++) {
//				if ((i->second.type == audioType::BGM)) {
//					bool isSelected = (audioBGMItemIndex == ite);
//					if (ImGui::Selectable((i->first).c_str(), isSelected)) {
//						selectedBGMAudio = ite;  // Save the selected item
//					}
//					if (isSelected) {
//						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//					}
//				}
//			}
//
//			ImGui::EndCombo();
//
//		}/////////////////////////////
//		//Select fixed
//		if (selectedBGMAudio != NO_ENTITY && selectedBGMAudio != audioBGMItemIndex) {
//			audioBGMItemIndex = selectedBGMAudio;  // Update the selected item	
//			audioSystemType::changeBGM(audioBGMKeys[selectedBGMAudio]);
//		}
//		if (ImGui::SliderFloat("BGM Master Volume", &masterBGMVol, 0.0, 1.0, "%.2f")) {
//			if (selectedBGMAudio != NO_ENTITY) {
//				//auto& audioAsset = assetsManager.getAsset<audioType>(audioBGMKeys[selectedBGMAudio]);
//				//audioAsset.
//				//componentFactory.setComponent<audioComponentType>();
//				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
//				audioType currBGMAudio = assetsManager.getAsset<audioType>(audioBGMKeys[selectedBGMAudio]);
//				int bgmChannelId = audioSystemType::getChannelIdBySoundAsset(currBGMAudio.sound);
//
//				audioSystemType::adjustBGM(masterBGMVol);
//				audioSystemType::setChannelVolume(bgmChannelId, masterBGMVol, currBGMAudio.volume);
//			}
//		}
//
//		if (ImGui::SliderFloat("SFX Master Volume", &masterSFXVol, 0.0, 1.0, "%.2f")) {
//			if (selectedSFXAudio != NO_ENTITY) {
//				/*auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
//				audioAsset.volume = masterSFXVol;*/
//				//componentFactory.setComponent<audioComponentType>();
//				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
//				audioSystemType::adjustSFX(masterSFXVol);
//
//			}
//		}
//
//
//		//Select fixed
//		if (ImGui::BeginCombo("Audio", ((audioSFXItemIndex >= 0) && (assetsManager.getAssetCount<audioType>() > 0) && selectedSFXAudio < (audioSFXCount + audioBGMCount) ? (audioKeys[selectedSFXAudio]).c_str() : "Select SFX Audio"))) {
//			int ite = 0;
//			for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end(); ++i, ite++) {
//				if ((i->second.type == audioType::SFX || i->second.type == audioType::BGM)) {
//					bool isSelected = (audioSFXItemIndex == audioSFXCount);
//					if (ImGui::Selectable((i->first).c_str(), isSelected)) {
//						// Save the selected item
//						selectedSFXAudio = ite;
//					}
//					if (isSelected) {
//						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//					}
//				}
//				//if ((i->second.type == audioType::BGM)) {
//				//	bool isSelected = (audioBGMItemIndex == audioBGMCount);
//				//	if (ImGui::Selectable((i->first).c_str(), isSelected)) {
//				//		audioBGMItemIndex = ite;  // Update the selected item	
//				//		selectedBGMAudio = ite;  // Save the selected item
//
//				//	}
//				//	if (isSelected) {
//				//		ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//				//	}
//				//}
//			}
//
//			ImGui::EndCombo();
//
//		}/////////////////////////////
//		if (selectedSFXAudio != NO_ENTITY) {
//			if (selectedSFXAudio != audioSFXItemIndex) {
//				//audioBGMItemIndex = selectedBGMAudio;  // Update the selected item	
//				audioSFXItemIndex = selectedSFXAudio;  // Update the selected item	
//				/*audioSystemType::loadBank(audioKeys[selectedSFXAudio], FMOD_STUDIO_LOAD_BANK_NORMAL);
//				audioSystemType::loadEvent(audioKeys[selectedSFXAudio]);
//				audioSystemType::playEvent(audioKeys[selectedSFXAudio]);*/
//				//auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
//				//// Play the sound using FMOD
//				//FMOD::Channel* channel = nullptr;
//				//FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
//				//	audioAsset.sound,
//				//	nullptr,
//				//	false,
//				//	&channel
//				//);
//
//				//if (result != FMOD_OK) {
//				//	std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << " while playing: " << audioKeys[selectedSFXAudio] << std::endl;
//				//
//				//}else
//
//				//// Configure channel settings
//				//if (channel) {
//				//	float masterVolume = audioType::BGM ? audioSystemType::getBGM(): audioSystemType::getSFXMaster();
//				//	channel->setVolume(masterVolume * audioAsset.volume); // Volume range: 0.0f to 1.0f
//				//	channel->setMode(FMOD_LOOP_NORMAL); // Enables looping
//				//	channel->setLoopCount(0); // Infinite loop for BGM, once for SFX
//				//	//sgpImplementation->mChannels[sgpImplementation->mnNextChannelId++] = channel;
//				//}
//
//
//				//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
//				//THIS LINE HERE
//				//audioSystemType::playAudio(audioKeys[selectedSFXAudio]);
//				//playAudio("Mini-Level-Starting-Breath_1");
//
//			}
//
//
//		}
//		//Select fixed
//		//Wrap in a component container
//		//auto audioMap = assetsManager.getAllAssets<audioType>();
//		//if (audioKeys.size() == 0) {
//		//	for (std::unordered_map<std::string, audioType>::iterator i = audioMap.begin(); i != audioMap.end() ; ++i) {
//		//		std::cout << "SFX Audio type" << i->second.type << std::endl;
//		//		audioKeys.emplace_back(i->first);
//		//		//texCount = 0;
//		//	}
//		//}
//		//
//
//		if (ImGui::SliderFloat("Audio Volume", &sfxVol, 0.0, 1.0, "%.2f")) {
//			if (selectedSFXAudio != NO_ENTITY) {
//				auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
//				audioAsset.volume = sfxVol;
//
//				int bgmChannelId = audioSystemType::getChannelIdBySoundAsset(audioAsset.sound);
//				float masterVol = audioAsset.type == audioAsset.BGM ? audioSystemType::getBGM() : audioSystemType::getSFX();
//				audioSystemType::setChannelVolume(bgmChannelId, masterVol, audioAsset.volume);
//				//componentFactory.setComponent<audioComponentType>();
//				//componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
//			}
//		}
//
//		if (selectedSFXAudio != NO_ENTITY) {
//			auto audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
//			sfxVol = audioAsset.volume;
//		}
//		/*if (selectedBGMAudio != NO_ENTITY) {
//			auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedBGMAudio]);
//			bgmVol = audioAsset.volume;
//		}*/
//		gui::end();
//		//gui::begin("Prefabs");
//
//		//static char prefabName[256] = "Prefab";
//		////ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);
//
//		//ImGui::InputTextWithHint("Prefab Name", "Required to add Prefabs", prefabName, 256);
//		//if (ImGui::Button("Add Prefab")) {
//		//	//Find first of inactive
//		//	//for (std::size_t i{};i < maxEntity; ++i) {
//		//		//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
//		//		//if (componentFactory.getEntityStatus(i) == entityStatus::kInactive) {
//		//	bool duplicate = false;
//		//	std::string PrefabName{ prefabName };
//
//		//	fileManagerType::getInstance().forEachFileInDirectory("../Extern/Assets/Prefab", [&duplicate, &PrefabName](const std::filesystem::directory_entry& file) {
//		//		duplicate = file.path().stem().string() == PrefabName;
//		//		});
//
//		//	//for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i){
//		//	////for (prefabInfoType item : prefabArrayRf) {
//		//	//	if (componentFactory.getPrefabName(i) == PrefabName) {
//		//	//		duplicate = true;
//		//	//	}
//		//	//}
//		//	if (!duplicate && engineType::selectedEntity!= NO_ENTITY) {
//		//		componentFactory.savePrefab(engineType::selectedEntity, PrefabName);
//		//		////selectedEntity = NO_ENTITY; //Deselect whatever object is selected rn;
//		//		////CHANGE THE ENTITY VALUES
//		//		//xformComponentType xform;
//		//		//xform.scale.x = scale[0];
//		//		//xform.scale.y = scale[1];
//		//		//xform.rotation = rot[0];
//		//		//positionComponentType posData;
//		//		//posData.pos.x = pos[0];
//		//		//posData.pos.y = pos[1];
//
//		//		//colorComponentType clrData;
//		//		//clrData.r = color[0];
//		//		//clrData.g = color[1];
//		//		//clrData.b = color[2];
//		//		//clrData.a = color[3];
//		//		///*May add texture to prefab in the future
//		//		//selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
//		//		//texItemIndex++;*/
//		//		//boxCollider2DComponentType colliData;
//		//		//colliData.isGrid = checkBox;
//		//		//colliData.width = 1.0f;
//		//		//colliData.height = 1.0f;
//
//		//		////int i = prefabArrayRf.end() - prefabArrayRf.begin();
//		//		////componentFactory.setComponent<xformComponentType>(i, xform);
//		//		////componentFactory.setComponent<positionComponentType>(i, posData);
//		//		////componentFactory.setComponent<colorComponentType>(i, clrData);
//		//		////componentFactory.setComponent<boxCollider2DComponentType>(i, colliData);
//
//		//		//componentFactory.setPrefabComponent<xformComponentType>(newPrefabID, xform);
//		//		//componentFactory.setPrefabComponent<positionComponentType>(newPrefabID, posData);
//		//		//componentFactory.setPrefabComponent<colorComponentType>(newPrefabID, clrData);
//		//		//componentFactory.setPrefabComponent<boxCollider2DComponentType>(newPrefabID, colliData);
//		//	}
//		//	else {
//		//		ImGui::Text("Duplicate Detected. Unable to add");
//		//	}
//
//		//}
//
//		//gui::end();
//
//		gui::begin("Inspector");
//
//
//		ImGui::SeparatorText("Object");
//		if (ImGui::Button("Add Game Object")) {
//			componentFactory.addSquareEntity();
//			pngDebug::output("Object Added");
//
//		}
//		if (ImGui::Button("Clone Game Object")) {
//			//eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, [](){}));
//			if (selectedEntity != NO_ENTITY) {
//				componentFactory.cloneEntity(selectedEntity);
//				pngDebug::output("Object Cloned");
//			}
//			else {
//				pngDebug::output("Select a valid object!");
//			}
//
//		}
//
//		// If DEL key is pressed, delete the selected entity
//		if (InputHandler::deleteCurrEntity && (componentFactory.entityIsValid(selectedEntity) && componentFactory.entityIsActive(selectedEntity))) {
//			componentFactory.removeEntity(selectedEntity);
//			entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));
//			selectedEntity = NO_ENTITY;
//
//			InputHandler::deleteCurrEntity = false;
//		}
//		if (ImGui::Button("Delete Game Object")) {
//			if (selectedEntity != NO_ENTITY) {
//				//eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));
//
//				componentFactory.removeEntity(selectedEntity);
//				pngDebug::output("Object Deleted");
//				entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));
//				selectedEntity = NO_ENTITY;
//				selectedTex = NO_ENTITY;
//				texItemIndex = NO_ENTITY;
//				currItemIndex = NO_ENTITY;
//				//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//
//			}
//
//		}
//
//		if (ImGui::Button("Delete All Game Objects")) {
//			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));
//
//			//componentFactory.removeEntity(selectedEntity);
//			pngDebug::output("All Objects Deleted");
//			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
//			selectedEntity = NO_ENTITY;
//			currItemIndex = NO_ENTITY;
//			//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//
//		}
//
//		if (selectedEntity != NO_ENTITY) {
//			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
//			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
//			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(selectedEntity);
//			textureComponentType texData = componentFactory.getComponentData<textureComponentType>(selectedEntity);
//			boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(selectedEntity);
//			spriteSheetComponentType spriteSheetData = componentFactory.getComponentData<spriteSheetComponentType>(selectedEntity);
//
//			scale[0] = xformData.scale.x;
//			scale[1] = xformData.scale.y;
//			rot[0] = xformData.rotation;
//			pos[0] = posData.pos.x;
//			pos[1] = posData.pos.y;
//			zComp = static_cast<float>(posData.layer);
//			color[0] = colorData.r;
//			color[1] = colorData.g;
//			color[2] = colorData.b;
//			color[3] = colorData.a;
//			selectedTex = static_cast<int>(std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin());
//			ssRowsVar = spriteSheetData.rows;
//			ssColumnsVar = spriteSheetData.columns;
//			animationSpeedVar = spriteSheetData.animationSpeed;
//			texItemIndex++;
//			checkBox = colliData.isGrid;
//
//		}
//		//ideally add or delete component
//
//		ImGui::SeparatorText("Set Camera Position");
//		if (recalculate) {
//			cachedCamInputWidth = ImGui::GetContentRegionAvail().x / 3.0f;
//		}
//
//		ImGui::PushItemWidth(cachedCamInputWidth - 10); // Slightly reduce to account for spacing
//		ImGui::InputFloat("##X", &camera.getPosition().x, 10.0f, 10.0f, "%.0f");
//		ImGui::SameLine();
//		ImGui::InputFloat("##Y", &camera.getPosition().y, 10.0f, 10.0f, "%.0f");
//		ImGui::SameLine();
//		ImGui::InputFloat("##Z", &camera.getOrthographicSize(), 10.0f, 10.0f, "%.0f");
//		ImGui::PopItemWidth(); // Reset width for subsequent widgets
//
//		camera.setOrthographicSize(std::clamp(camera.getOrthographicSize(), 10.f, 3000.f));
//
//		ImGui::SeparatorText("Settings");
//
//
//		/// <summary>
//		/// COLOR PICKER FOR BACKGROUND & OBJECTS (IF TEXTURE COLOR IS MODIFIABLE)
//		/// </summary>
//		//ImGui::ColorPicker4("Color Picker", color);
//
//		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
//			if (selectedEntity != NO_ENTITY) {
//				xformComponentType xformData;
//				xformData.rotation = rot[0];
//				xformData.scale.x = scale[0];
//				xformData.scale.y = scale[1];

//			}
//		}
//
//		ImGui::SeparatorText("Position");
//
//		float inspectorWidth = ImGui::GetContentRegionAvail().x / 3.0f - 10; // Adjust width
//		ImGui::PushItemWidth(inspectorWidth);
//
//		// InputFloat fields for position
//		bool posChanged = false;
//		bool zChanged = false;
//		if (ImGui::InputFloat("##posX", &pos[0], 10.0f, 10.0f, "%.2f")) {
//			posChanged = true;
//		}
//		ImGui::SameLine();
//		if (ImGui::InputFloat("##posY", &pos[1], 10.0f, 10.0f, "%.2f")) {
//			posChanged = true;
//		}
//		ImGui::SameLine();
//		if (ImGui::InputFloat("##posZ", &zComp, 1.0f, 1.0f, "%1.f")) {
//			zChanged = true;
//		}
//
//		if (posChanged && selectedEntity != NO_ENTITY) {
//			positionComponentType posData;
//			posData.pos.x = pos[0];
//			posData.pos.y = pos[1];
//			posData.layer = static_cast<std::size_t>(zComp);
//			componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
//		}
//
//		if (zChanged && selectedEntity != NO_ENTITY) {
//			positionComponentType posData;
//			posData.pos.x = pos[0];
//			posData.pos.y = pos[1];
//			posData.layer = static_cast<std::size_t>(zComp);
//			componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
//		}
//
//
//
//		/// <summary>
//		/// SCALE, ROTATE & TRANSLATE SLIDERS OF TEXTURE/OBJECT
//		/// </summary>
//		ImGui::SeparatorText("Scale");
//		bool scaleChanged = false;
//		if (ImGui::InputFloat("###ScaleX", &scale[0], 0.5f, 0.5f, "%.2f")) {
//			scaleChanged = true;
//		}
//		ImGui::SameLine();
//		if (ImGui::InputFloat("##ScaleY", &scale[1], 0.5f, 0.5f, "%.2f")) {
//			scaleChanged = true;
//		}
//
//		if (scaleChanged && selectedEntity != NO_ENTITY) {
//			xformComponentType xformData;
//			xformData.scale.x = scale[0];
//			xformData.scale.y = scale[1];
//			xformData.rotation = rot[0];
//			componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
//		}
//
//		ImGui::PopItemWidth();
//
//		if (selectedEntity == NO_ENTITY) { //Change the color for background only when nothing is selected
//			if (currItemIndex == -2) {
//				for (int i = 0; i < 3; i++) {
//					bg[i] = color[i];
//				}
//			}
//
//		}
//		else {
//			colorComponentType clr{};
//			clr.r = color[0];
//			clr.g = color[1];
//			clr.b = color[2];
//			clr.a = color[3];
//			componentFactory.setComponent<colorComponentType>(selectedEntity, clr);
//		}
//		std::string objectName = "GameObject";
//		// Load all texture assets for material
//		auto texMap = assetsManager.getAllAssets<textureType>();
//		if (texKeys.size() == 0) {
//			for (std::unordered_map<std::string, textureType>::iterator i = texMap.begin(); i != texMap.end(); ++i) {
//				texKeys.emplace_back(i->first);
//				//texCount = 0;
//			}
//		}
//
//		// Recalculate texItemIndex and selectedTex based on the current selectedEntity
//		if (selectedEntity != NO_ENTITY) {
//			if (componentFactory.hasComponent<textureComponentType>(selectedEntity)) {
//				auto& texComponent = componentFactory.getComponentData<textureComponentType>(selectedEntity);
//
//				// Find the index of the currently assigned texture in texMap
//				int index = 0;
//				bool found = false;
//				for (auto it = texMap.begin(); it != texMap.end(); ++it, ++index) {
//					if (it->first == texComponent.textureName) {
//						texItemIndex = index;   // Update the selected index
//						selectedTex = index;    // Update the selected texture index
//						found = true;
//						break;
//					}
//				}
//				if (!found) {
//					// Texture not found in texMap
//					texItemIndex = NO_ENTITY;
//					selectedTex = NO_ENTITY;
//				}
//			}
//			else {
//				// No texture assigned to this entity
//				texItemIndex = NO_ENTITY;
//				selectedTex = NO_ENTITY;
//			}
//		}
//		else {
//			// No entity selected
//			texItemIndex = NO_ENTITY;
//			selectedTex = NO_ENTITY;
//		}
//
//		// Prepare the texture name to display
//		std::string currentTextureName = "Select Texture";
//		if (texItemIndex >= 0 && static_cast<std::size_t>(texItemIndex) < texMap.size()) {
//			auto it = texMap.begin();
//			std::advance(it, texItemIndex);
//			currentTextureName = it->first;
//		}
//
//		// Display the combo box
//		if (ImGui::BeginCombo("Material", currentTextureName.c_str())) {
//			int index = 0;
//			for (auto it = texMap.begin(); it != texMap.end(); ++it, ++index) {
//				bool isSelected = (texItemIndex == index);
//				if (ImGui::Selectable(it->first.c_str(), isSelected)) {
//					texItemIndex = index;  // Update the selected item
//					selectedTex = index;   // Save the selected item
//
//					textureComponentType texComponentData{};
//					texComponentData.textureName = it->first;
//
//					if (selectedEntity != NO_ENTITY) {
//						componentFactory.setComponent<textureComponentType>(selectedEntity, texComponentData);
//					}
//				}
//
//				if (isSelected) {
//					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//				}
//			}
//			ImGui::EndCombo();
//		}
//
//
//		ImGui::SeparatorText("SpriteSheet");
//		// InputFloat fields for position
//		bool ssRowsChanged = false;
//		bool ssColumnsChanged = false;
//		bool ssAnimationSpeed = false;
//		if (ImGui::InputScalar("##SSrows", ImGuiDataType_U64, &ssRowsVar)) {
//			ssRowsChanged = true;
//		}
//		if (ImGui::InputScalar("##SScolumns", ImGuiDataType_U64, &ssColumnsVar)) {
//			ssColumnsChanged = true;
//		}
//		if (ImGui::InputFloat("##SSanimationSpeed", &animationSpeedVar, 0.5f, 0.5f, "%.1f")) {
//			ssAnimationSpeed = true;
//		}
//
//		if (ssRowsChanged && selectedEntity != NO_ENTITY) {
//			spriteSheetComponentType spriteSheetData;
//			spriteSheetData.rows = ssRowsVar;
//			spriteSheetData.columns = ssColumnsVar;
//			spriteSheetData.animationSpeed = animationSpeedVar;
//			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
//		}
//
//		if (ssColumnsChanged && selectedEntity != NO_ENTITY) {
//			spriteSheetComponentType spriteSheetData;
//			spriteSheetData.rows = ssRowsVar;
//			spriteSheetData.columns = ssColumnsVar;
//			spriteSheetData.animationSpeed = animationSpeedVar;
//			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
//		}
//		if (ssAnimationSpeed && selectedEntity != NO_ENTITY) {
//			spriteSheetComponentType spriteSheetData;
//			spriteSheetData.rows = ssRowsVar;
//			spriteSheetData.columns = ssColumnsVar;
//			spriteSheetData.animationSpeed = animationSpeedVar;
//			componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, spriteSheetData);
//		}
//
//
//		if (selectedEntity != NO_ENTITY) {
//			// Retrieve the script component of the selected entity
//			if (componentFactory.hasComponent<scriptComponentType>(selectedEntity)) {
//				auto& scriptComponent = componentFactory.getComponentData<scriptComponentType>(selectedEntity);
//				curScript = scriptComponent.scriptName; // Update `curScript` to match the current entity
//			}
//			else {
//				curScript.clear(); // Clear if no script is associated with this entity
//			}
//		}
//
//		const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& scriptClassMap = scriptEngineType::getInstance().getEntityClassesMap();
//		//Selction for script
//		if (ImGui::BeginCombo("Script", curScript.empty() ? "Select Script" : curScript.c_str())) {
//			std::for_each(std::begin(scriptClassMap), std::end(scriptClassMap), [this](const std::pair<const std::string, std::unique_ptr<scriptClassType>>& scriptClass) {
//				bool isSelected = !curScript.empty();
//				if (ImGui::Selectable(scriptClass.first.c_str(), isSelected)) {
//					curScript = scriptClass.first;
//					if (selectedEntity != NO_ENTITY) {
//						currentContext.getEditorContext().reloadScript = true;
//						scriptComponentType scriptComponent{};
//						scriptComponent.scriptName = scriptClass.first;
//						scriptComponent.referencedEntity = std::vector<entityType>();
//						componentFactory.setComponent<scriptComponentType>(selectedEntity, scriptComponent);
//					}
//				}
//				if (isSelected) {
//					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//				}
//				});
//			ImGui::EndCombo();
//		}
//
//		static std::string curRefEntity{};
//		static entityType curRefEntityID{ NO_ENTITY };
//		static std::string curNewRefEntity{};
//		static entityType curNewRefEntityID{ NO_ENTITY };
//		if (componentFactory.hasComponent<scriptComponentType>(selectedEntity)) {
//			const std::vector<entityType>& referencedEntityList = componentFactory.getComponentData<scriptComponentType>(selectedEntity).referencedEntity;
//			if (ImGui::BeginCombo("Ref Entity", curRefEntity.empty() ? "Select Ref Entity" : curRefEntity.c_str(), ImGuiComboFlags_WidthFitPreview)) {
//				std::for_each(std::begin(referencedEntityList), std::end(referencedEntityList), [](const entityType& entity) {
//					bool isSelected = !curRefEntity.empty();
//					if (ImGui::Selectable(std::to_string(entity).c_str(), isSelected)) {
//						curRefEntity = std::to_string(entity);
//						curRefEntityID = entity;
//					}
//					});
//				ImGui::EndCombo();
//			}
//			ImGui::SameLine();
//
//			if (ImGui::Button("Remove Ref")) {
//				std::vector<entityType> newRefEntity(referencedEntityList.end() - referencedEntityList.begin());
//				std::vector<entityType>::const_iterator end = std::copy_if(referencedEntityList.begin(), referencedEntityList.end(), newRefEntity.begin(), [](const entityType& ID) {return ID != curRefEntityID; });
//				newRefEntity.resize(end - newRefEntity.begin());
//				scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(selectedEntity).scriptName, std::move(newRefEntity) };
//				componentFactory.setComponent<scriptComponentType>(selectedEntity, std::move(newComponent));
//				curRefEntity = "";
//				curRefEntityID = NO_ENTITY;
//				currentContext.getEditorContext().reloadScript = true;
//			}
//
//			if (ImGui::BeginCombo("Existing Entity", curNewRefEntity.empty() ? "Select New Ref Entity" : curNewRefEntity.c_str(), ImGuiComboFlags_WidthFitPreview)) {
//				for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
//					bool isSelected = !curNewRefEntity.empty();
//					if (componentFactory.entityIsActive(i)) {
//						if (ImGui::Selectable(std::to_string(i).c_str(), isSelected)) {
//							curNewRefEntity = std::to_string(i);
//							curNewRefEntityID = i;
//						}
//					}
//
//				}
//				ImGui::EndCombo();
//			}
//			ImGui::SameLine();
//
//			if (ImGui::Button("Add Ref")) {
//				if (std::find(std::begin(referencedEntityList), std::end(referencedEntityList), curNewRefEntityID) == referencedEntityList.end()) {
//					std::vector<entityType> newRefEntity(referencedEntityList.end() - referencedEntityList.begin());
//					std::copy(std::begin(referencedEntityList), std::end(referencedEntityList), std::begin(newRefEntity));
//					newRefEntity.emplace_back(curNewRefEntityID);
//					scriptComponentType newComponent{ componentFactory.getComponentData<scriptComponentType>(selectedEntity).scriptName, std::move(newRefEntity) };
//					componentFactory.setComponent<scriptComponentType>(selectedEntity, std::move(newComponent));
//					curNewRefEntity = "";
//					curNewRefEntityID = NO_ENTITY;
//					currentContext.getEditorContext().reloadScript = true;
//				}
//			}
//		}
//
//
//		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
//		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
//		ImGui::Checkbox("is Grid?", &checkBox);
//
//		if (checkBox && selectedEntity != NO_ENTITY) {
//			boxCollider2DComponentType xBoxData;
//			xBoxData.isGrid = checkBox;
//			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
//
//
//		}
//		else if (!checkBox && selectedEntity != NO_ENTITY) {
//			boxCollider2DComponentType xBoxData;
//			xBoxData.isGrid = checkBox;
//			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
//		}
//		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;
//
//		// Create the ImGui Combo dropdown list
//		if (selectedEntity) {
//			currItemIndex = static_cast<int>(selectedEntity);
//		}
//		if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(selectedEntity)).c_str() : currItemIndex == -2 ? "Background" : "Select Object")) {
//			if (ImGui::Selectable("Background", true)) {
//				currItemIndex = -2;
//				selectedEntity = NO_ENTITY;
//				ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//				for (int i = 0; i < 3; i++) {
//					color[i] = bg[i];
//				}
//			}
//			else {
//				for (int i = 0; i < entitiesArr.size(); i++) {
//					bool isSelected = (currItemIndex == entitiesArr[i]);
//					if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
//						currItemIndex = static_cast<int>(entitiesArr[i]);  // Update the selected item
//						selectedEntity = entitiesArr[i];  // Save the selected item
//
//					}
//					if (isSelected) {
//						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
//					}
//
//					//itemSelected = true;
//				}
//			}
//
//
//			ImGui::EndCombo();
//		}
//
//		//componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
//		gui::end();
//
//
//		gui::begin("Debugging Window");
//		ImGui::BeginChild("scrolling");
//		//Possible code to use/ Reference. 
//		//ImGui::DockSpaceOverViewport( 1, ImGui::GetMainViewport());// , ImGuiDockNodeFlags_PassthruCentralNode);
//
//
//
//		///Sample Code/ How to use pngDebug::output();
//		/* Ensure that you have debugging.h and that this call is made in between the gui::begin and gui::end */
//		/*
//		componentFactory.addEntity();
//		std::string ssdf{"Component amount after add:"};
//		ssdf += std::to_string(componentFactory.getEntityCount());
//		ssdf += "\n";
//		pngDebug::output(ssdf, r, g, blue);
//		*/
//		/////////////////////////// FPS //////////////////////////////
//		//png::FPSControlType& fpsControl = FPSControlType::getInstance();
//		//double currentFPS = fpsControl.getFPS();
//
//		std::string fps{ "Average FPS: " };
//
//		fps += "%d fps\n";
//		//pngDebug::output(fps, currentFPS, 255, 255, 255);
//
//		std::string str = "Debugging output: ";
//
//		pngDebug::EntityDetails& ent = pngDebug::EntityDetails::getOutput();
//
//		//test output is here
//		pngDebug::checkThisForMe(ent.getStrings().size(), false, 0);
//
//		for (std::string singular_string : ent.getStrings()) {
//			str += singular_string;
//		}
//
//		pngDebug::output(str, 0, 255, 255);
//		str = "";
//
//		pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
//
//
//		for (std::string string2 : debug.getStrings()) {
//			str += "\n";
//			str += string2;
//			//str += "\n";
//		}
//
//
//
//
//		pngDebug::output(str, 255, 100, 255);
//		ImGui::EndChild();
//		/////////////////////////// FPS DEBUG END //////////////////////////////
//		/* ImGui Mouse Cursor Output Delete */
//		if (debug.getStrings().size() > 10) {
//			debug.deleteOutput(0);
//		}
//
//		//Cache imgui menu dimensions (for camera as of now). If resized, recalculate
//		if (recalculate) {
//			recalculate = false;
//		}
//		// update physics system
//		signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
//		//signatureType renderSignature = systemManager.getSignature(systemIDType::renderingSysID);
//
//		//phySystemInstance.update();
//
//		glfwPollEvents();
//
//		systemManager.update();
//
//
//		gui::end();
//
//		gui::render();
//
//		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
//		if (currentContext.getEditorContext().reloadIndex == true) {
//			selectedEntity = NO_ENTITY;
//			currItemIndex = NO_ENTITY;
//			currentContext.getEditorContext().reloadIndex = false;
//		}
//		/* End of ImGui code chunk*/
//		/* Swap front and back buffers */
//		glfwSwapBuffers(window);
//		/****** Render End*******/
//		/* Poll for and process events */
//		eventManager.dispatchEvent();
//
//
//
//
//		//Check for whether engine continue
//		if (glfwWindowShouldClose(window)) {
//			return false;
//		}
//		return true;
//	}


	//void HUDSystem::RenderUI(audioComponentType &audio) {
	//	(void)audio;
	//	//ImGui_ImplOpenGL2_NewFrame();
	//	ImGui_ImplGlfw_NewFrame();
	//	ImGui::NewFrame();
	//	
	//	//Whole screen
	//	ImVec2 screenSize = ImGui::GetIO().DisplaySize; // Get the current display size
	//	ImGui::SetNextWindowSize(screenSize);
	//	ImGui::SetNextWindowPos(ImVec2(0, 0)); // Position at the top-left corner
	//	ImGui::Begin("Main Engine GUI", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize);
	//	ImDrawList* draw_list = ImGui::GetWindowDrawList();
	//	// Custom colors for the buttons
	//	ImU32 playButtonColor = IM_COL32(0, 200, 0, 255);  // Green color for Play
	//	ImU32 pauseButtonColor = IM_COL32(200, 0, 0, 255); // Red color for Pause

	//	// Set positions for the buttons
	//	ImVec2 buttonPlayPos = ImVec2(screenSize.x/2, 20); // Position for the Play button
	//	ImVec2 buttonPausePos = ImVec2(100, 10); // Position for the Pause button
	//	ImGui::SetCursorScreenPos(buttonPlayPos);
	//	// Customize Play Button
	//	ImGui::PushStyleColor(ImGuiCol_Button, playButtonColor);
	//	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(0, 255, 0, 255)); // Bright green on hover
	//	ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(0, 180, 0, 255)); // Darker green when pressed
	//	if (ImGui::Button("Play")) {
	//		std::cout << "Play button pressed" << std::endl;
	//		
	//	}
	//	ImGui::PopStyleColor(3); // Pop the three style colors for Play

	//	ImGui::SameLine(); // Keep the next button on the same line

	//	// Customize Pause Button
	//	ImGui::PushStyleColor(ImGuiCol_Button, pauseButtonColor);
	//	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(255, 0, 0, 255)); // Bright red on hover
	//	ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(180, 0, 0, 255)); // Darker red when pressed
	//	if (ImGui::Button("Pause")) {
	//		std::cout << "Pause button pressed" << std::endl;
	//	}
	//	ImGui::PopStyleColor(3); // Pop the three style colors for Pause


	//	// Define the rectangle's position and size
	//	ImVec2 rectPos = ImGui::GetCursorScreenPos(); // Current cursor position
	//	ImVec2 rectSize = ImVec2(screenSize); // Size of the rectangle

	//	// Define the color
	//	ImU32 color = IM_COL32(0, 0, 0, 255); // Red color with full opacity

	//	// Draw the colored rectangle
	//	draw_list->AddRectFilled(ImVec2(0, 0), ImVec2(rectPos.x + rectSize.x, rectPos.y + rectSize.y), color);
	//	//Grey screen
	//	draw_list->AddRectFilled(ImVec2(screenSize.x/4, 50), ImVec2(3 * screenSize.x/4, screenSize.y/2), IM_COL32(128, 128, 128, 255));

	//	//if (ImGui::CollapsingHeader("Settings")) {
	//	//	ImGui::SliderFloat("Volume", &volume.volume, 0.0f, 1.0f);
	//	//}

	//	//if (ImGui::CollapsingHeader("Game View")) {
	//	//		ImGui::Text("Game Texture:");
	//	//		ImGui::Image(nullptr, ImVec2(800, 600));			
	//	//}
	//	 // Get the current window's draw list
	//	

	//	ImGui::End();

	//	ImGui::Render();
	//}void HUDSystem::RenderUI(audioComponentType &audio) {
	//	(void)audio;
	//	//ImGui_ImplOpenGL2_NewFrame();
	//	ImGui_ImplGlfw_NewFrame();
	//	ImGui::NewFrame();
	//	
	//	//Whole screen
	//	ImVec2 screenSize = ImGui::GetIO().DisplaySize; // Get the current display size
	//	ImGui::SetNextWindowSize(screenSize);
	//	ImGui::SetNextWindowPos(ImVec2(0, 0)); // Position at the top-left corner
	//	ImGui::Begin("Main Engine GUI", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize);
	//	ImDrawList* draw_list = ImGui::GetWindowDrawList();
	//	// Custom colors for the buttons
	//	ImU32 playButtonColor = IM_COL32(0, 200, 0, 255);  // Green color for Play
	//	ImU32 pauseButtonColor = IM_COL32(200, 0, 0, 255); // Red color for Pause

	//	// Set positions for the buttons
	//	ImVec2 buttonPlayPos = ImVec2(screenSize.x/2, 20); // Position for the Play button
	//	ImVec2 buttonPausePos = ImVec2(100, 10); // Position for the Pause button
	//	ImGui::SetCursorScreenPos(buttonPlayPos);
	//	// Customize Play Button
	//	ImGui::PushStyleColor(ImGuiCol_Button, playButtonColor);
	//	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(0, 255, 0, 255)); // Bright green on hover
	//	ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(0, 180, 0, 255)); // Darker green when pressed
	//	if (ImGui::Button("Play")) {
	//		std::cout << "Play button pressed" << std::endl;
	//		
	//	}
	//	ImGui::PopStyleColor(3); // Pop the three style colors for Play

	//	ImGui::SameLine(); // Keep the next button on the same line

	//	// Customize Pause Button
	//	ImGui::PushStyleColor(ImGuiCol_Button, pauseButtonColor);
	//	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(255, 0, 0, 255)); // Bright red on hover
	//	ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(180, 0, 0, 255)); // Darker red when pressed
	//	if (ImGui::Button("Pause")) {
	//		std::cout << "Pause button pressed" << std::endl;
	//	}
	//	ImGui::PopStyleColor(3); // Pop the three style colors for Pause


	//	// Define the rectangle's position and size
	//	ImVec2 rectPos = ImGui::GetCursorScreenPos(); // Current cursor position
	//	ImVec2 rectSize = ImVec2(screenSize); // Size of the rectangle

	//	// Define the color
	//	ImU32 color = IM_COL32(0, 0, 0, 255); // Red color with full opacity

	//	// Draw the colored rectangle
	//	draw_list->AddRectFilled(ImVec2(0, 0), ImVec2(rectPos.x + rectSize.x, rectPos.y + rectSize.y), color);
	//	//Grey screen
	//	draw_list->AddRectFilled(ImVec2(screenSize.x/4, 50), ImVec2(3 * screenSize.x/4, screenSize.y/2), IM_COL32(128, 128, 128, 255));

	//	//if (ImGui::CollapsingHeader("Settings")) {
	//	//	ImGui::SliderFloat("Volume", &volume.volume, 0.0f, 1.0f);
	//	//}

	//	//if (ImGui::CollapsingHeader("Game View")) {
	//	//		ImGui::Text("Game Texture:");
	//	//		ImGui::Image(nullptr, ImVec2(800, 600));			
	//	//}
	//	 // Get the current window's draw list
	//	

	//	ImGui::End();

	//	ImGui::Render();
	//}

}