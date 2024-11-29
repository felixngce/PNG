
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





namespace png {



	const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	float bg[3];
	entityType engineType::selectedEntity = SIZE_MAX;


	//std::string MatrixTests;
	//std::string VectorTests;
	static std::vector<std::size_t> entitiesArr{};
	static std::vector<prefabIDType> prefabArr{};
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
		componentFactory.init();
		assetsManager.init();
		png::physicsSystem phySystemInstance(componentFactory);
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


		gui::load();

		

		gui::begin("Dockspace");
		ImVec2 availableSize = currentContext.getEditorContext().getAvailableSize();
		ImVec2 screenPos = currentContext.getEditorContext().getWindowPosition();

		ImVec2 screenSize = availableSize;
		//std::cout << "screensize.y engine = " << screenSize.y;
		//std::cout << ", screensize.x engine = " << screenSize.x << "\n";

		InputHandler::isMouseInScreen(screenPos, screenSize); // must be called to update scene mouse position
		ImTextureID texID = (void*)(intptr_t)currentContext.getEditorContext().gameTextureID;
		ImGui::Image(texID, availableSize);

		
		// Check if mouse is in the screen, print the x and y coordinates

		// Check if mouse is in the screen, print the x and y coordinates

		//
		if (InputHandler::isEntityDragging) {
			InputHandler::getScenePosition(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
			InputHandler::mouseDragOffset = ImVec2(InputHandler::mouseDragPressPosx - InputHandler::mousePrevPos.x, InputHandler::mouseDragPressPosy - (InputHandler::mousePrevPos.y));
			//std::cout << "\nPress x: " << InputHandler::mouseDragPressPosx << ", Press y: " << InputHandler::mouseDragPressPosy;
			//std::cout << "\nOffset x: " << InputHandler::mouseDragOffset.x << ", Offset y: " << InputHandler::mouseDragOffset.y;
			InputHandler::mouseDragOffset = { 0.0, 0.0 };
		}

		// window minimize
		//void WindowFocusCallback(GLFWwindow * window, int focused, const InputEvents::Event & event);
		//InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), WindowFocusCallback);
		void HandleInput(GLFWwindow* window);

		//std::cout << "engine line 197" << std::endl;
		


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
		static char buf[64] = "DefaultScene.json";
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("Menu"))
			{
				if (ImGui::MenuItem("Save As..", "DefaultScene.json")) {
					componentFactory.saveFile(buf);
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();

		}
		ImGui::InputTextWithHint("Filename", "Filename to save to", buf, 64);

		ImGui::Text("Default Filename will be DefaultScene.json.");
		ImGui::Text("File will be overwritten if an ");
		ImGui::Text("existing file name is given.");
		gui::end();
		gui::begin("Inspector");


		static int entityCount = 0;
		static int prefabCount = 0;
		static int currItemIndex = -1;
		static int texItemIndex = -1;
		static std::string curScript{};

		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
		//ImGui::DebugStartItemPicker();
		//const std::vector<prefabInfoType> entitiesArr = componentFactory.factoryType::getPrefabArray();

		//ImGui::Checkbox("Render Background", &setBackground);
		//ImGui::Checkbox("Render Debug Drawing", &setDrawDebug);

		// if (ImGui::Button("Add Game Object")) {
		// 	eventManager.queueEvent(baseEventType(eventType::kAddObjectType, eventCategoryType::kFactoryEvent, []() {}));
		// }
		//std::vector<entityType> entitiesArr = componentFactory.getEntitiesWithSignature(renderSignature);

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


		static std::vector<std::string> texKeys;
		static int texCount = 0;
		static int selectedTex = 0;
		static int selectedPrefab = -1;
		static bool checkBox = false;
		static std::vector<float> extremeSizes = gui::getWindowSize();
		//ImGuiSliderFlags s = 3;
		static float scale[2] = { 0, 0 };
		static float rot[1] = { 0 };
		static float pos[2] = { 0 , 0 };
		static float color[4] = { 0, 0, 0, 0 };
		size_t maxEntity = componentFactory.getMaxEntity();

		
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

			for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i){
			//for (prefabInfoType item : prefabArrayRf) {
				if (componentFactory.getPrefabName(i) == PrefabName) {
					duplicate = true;
				}
			}
			if (!duplicate) {
				prefabIDType newPrefabID = componentFactory.addPrefab(engineType::selectedEntity, PrefabName);
				//selectedEntity = -1; //Deselect whatever object is selected rn;
				//CHANGE THE ENTITY VALUES
				xformComponentType xform;
				xform.scale.x = scale[0];
				xform.scale.y = scale[1];
				xform.rotation = rot[0];
				positionComponentType posData;
				posData.pos.x = pos[0];
				posData.pos.y = pos[1];

				colorComponentType clrData;
				clrData.r = color[0];
				clrData.g = color[1];
				clrData.b = color[2];
				clrData.a = color[3];
				/*May add texture to prefab in the future
				selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
				texItemIndex++;*/
				boxCollider2DComponentType colliData;
				colliData.isGrid = checkBox;
				colliData.width = 1.0f;
				colliData.height = 1.0f;

				//int i = prefabArrayRf.end() - prefabArrayRf.begin();
				//componentFactory.setComponent<xformComponentType>(i, xform);
				//componentFactory.setComponent<positionComponentType>(i, posData);
				//componentFactory.setComponent<colorComponentType>(i, clrData);
				//componentFactory.setComponent<boxCollider2DComponentType>(i, colliData);

				componentFactory.setPrefabComponent<xformComponentType>(newPrefabID, xform);
				componentFactory.setPrefabComponent<positionComponentType>(newPrefabID, posData);
				componentFactory.setPrefabComponent<colorComponentType>(newPrefabID, clrData);
				componentFactory.setPrefabComponent<boxCollider2DComponentType>(newPrefabID, colliData);
			}
			else {
				ImGui::Text("Duplicate Detected. Unable to add");
			}
					
					
					//break;
				//}
			//}
		}
		if (ImGui::Button("Save Prefab")) {
			componentFactory.savePrefab();
		}
		if (ImGui::Button("Delete Selected Prefab")) {
			if (selectedPrefab != -1) {
				componentFactory.removePrefab(selectedPrefab);
				//prefabArr[selectedPrefab];
			}
		}
		/////Test usage to get prefab name or ID///////
		//if (ImGui::Button("test print prefab name")) {
		//	//const std::vector<prefabInfoType>& prefabArrayRf = componentFactory.getPrefabArray();
		//	for (std::size_t i{}; i < componentFactory.getPrefabCount(); ++i) {
		//		std::string name = componentFactory.getPrefabName(i);
		//	}

		//}
		// //Create the ImGui Combo dropdown list DO NOT DELETEEEEEEEEEEE
		//if (ImGui::BeginCombo("Prefab", componentFactory.getPrefabCount() > 0 && selectedPrefab != -1 ? componentFactory.getPrefabName(selectedPrefab).c_str() : "Select Prefab")) {
		//	for (int i = 0; i < prefabArr.size(); i++) { //this loops through the prefabArray max size is size of prefab
		//		bool isSelected = (selectedPrefab == prefabArr[i]);
		//		if (ImGui::Selectable((componentFactory.getPrefabName(selectedPrefab)).c_str(), isSelected)) {
		//			selectedPrefab = prefabArr[i];  // Update the selected item
		//			//selectedPrefab = i;  // Save the selected item //Entity id might exceed this number
		//			//char* p = (prefabArrayRf[i].prefabName).data();
		//			selectedEntity = -1;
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
		//		selectedEntity = -1;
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
		//				selectedPrefab = -1;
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
			if (selectedEntity != -1) {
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
			selectedEntity = -1;
			
			InputHandler::deleteCurrEntity = false;
		}
		if (ImGui::Button("Delete Game Object")) {
			if (selectedEntity != -1) {
				//eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

				componentFactory.removeEntity(selectedEntity);
				pngDebug::output("Object Deleted");
				entitiesArr.erase(std::find(entitiesArr.begin(), entitiesArr.end(), selectedEntity));
				selectedEntity = -1;
				selectedTex = -1;
				texItemIndex = -1;
				currItemIndex = -1;
				//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

			}

		}

		if (ImGui::Button("Delete All Game Objects")) {
			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));

			//componentFactory.removeEntity(selectedEntity);
			pngDebug::output("All Objects Deleted");
			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
			selectedEntity = -1;
			currItemIndex = -1;
			//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

		}
		/*if (ImGui::Button("Delete Game Object")) {
			eventManager.queueEvent(baseEventType(eventType::kDeleteObjectType, eventCategoryType::kFactoryEvent, []() {}));
		}*/
		if (ImGui::Button("Serialize Game Object (Save & Clear)")) {
			eventManager.queueEvent(baseEventType(eventType::kSerializeScene, eventCategoryType::kFactoryEvent, []() {}));
			entitiesArr.erase(entitiesArr.begin(), entitiesArr.end());
			selectedEntity = -1;
			currItemIndex = -1;
		}
		if (ImGui::Button("Deserialize Game Object (Load)")) {
			eventManager.queueEvent(baseEventType(eventType::kDeSerializeScene, eventCategoryType::kFactoryEvent, []() {}));

		}



		if (selectedEntity != -1) {
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(selectedEntity);
			textureComponentType texData = componentFactory.getComponentData<textureComponentType>(selectedEntity);
			boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(selectedEntity);
			scale[0] = xformData.scale.x;
			scale[1] = xformData.scale.y;
			rot[0] = xformData.rotation;
			pos[0] = posData.pos.x;
			pos[1] = posData.pos.y;
			color[0] = colorData.r;
			color[1] = colorData.g;
			color[2] = colorData.b;
			color[3] = colorData.a;
			selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
			texItemIndex++;
			checkBox = colliData.isGrid;

		} else if (selectedPrefab != -1) {
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedPrefab);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedPrefab);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(selectedPrefab);
			textureComponentType texData = componentFactory.getComponentData<textureComponentType>(selectedPrefab);
			boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(selectedPrefab);
			scale[0] = xformData.scale.x;
			scale[1] = xformData.scale.y;
			rot[0] = xformData.rotation;
			pos[0] = posData.pos.x;
			pos[1] = posData.pos.y;
			color[0] = colorData.r;
			color[1] = colorData.g;
			color[2] = colorData.b;
			color[3] = colorData.a;
			//selectedTex = std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin();
			texItemIndex++;
			checkBox = colliData.isGrid;


		}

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
		

		ImGui::SeparatorText("Settings");
		ImGui::ColorPicker4("Color Picker", color);
		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
			if (selectedEntity != -1) {
				xformComponentType xformData;
				xformData.rotation = rot[0];
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}

		ImGui::SeparatorText("Position");

		float inspectorWidth = ImGui::GetContentRegionAvail().x / 2.0f - 10; // Adjust width
		ImGui::PushItemWidth(inspectorWidth);

		// InputFloat fields for position
		bool posChanged = false;
		if (ImGui::InputFloat("##posX", &pos[0], 10.0f, 10.0f, "%.2f")) {
			posChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##posY", &pos[1], 10.0f, 10.0f, "%.2f")) {
			posChanged = true;
		}

		if (posChanged && selectedEntity != -1) {
			positionComponentType posData;
			posData.pos.x = pos[0];
			posData.pos.y = pos[1];
			componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		}

		ImGui::PopItemWidth();

		if (ImGui::SliderFloat2("Scale", scale, 0.1, 10.0, "%.2f")) {
			if (selectedEntity != -1) {
				xformComponentType xformData;
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				xformData.rotation = rot[0];

				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}



		


		//ImGui::PushItemWidth(cachedCamInputWidth - 10); // Slightly reduce to account for spacing


		//if ((selectedEntity == -1) && componentFactory.entityIsActive(selectedEntity)) { // For drag and drop
			// Move the camera when no entity is selected
			//Camera::getInstance().updatePositionFromOffset(Vector2DType(InputHandler::mouseDragOffset.x, InputHandler::mouseDragOffset.y));
		//}
		/*else if (selectedEntity != -1) {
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


		if ((selectedEntity == -1) && png::factoryType::entityIsActive) { //for drag and drop
			positionComponentType posDragAndDrop;

			posDragAndDrop.pos.x = pos[0] + InputHandler::mouseDragOffset.x;
			posDragAndDrop.pos.y = pos[1] + InputHandler::mouseDragOffset.y;


			componentFactory.setComponent<positionComponentType>(selectedEntity, posDragAndDrop);

		}*/

		if (selectedEntity == -1) { //Change the color for background only when nothing is selected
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
		
		//Select went off
		if (ImGui::BeginCombo("Material", ( (texItemIndex >= 0) && (assetsManager.getAssetCount<textureType>() > 0 ) && selectedTex <= texCount ? (texKeys[selectedTex]).c_str() : "Select Texture"))) {
			//if (ImGui::Selectable("", true)) {
			//	currItemIndex = -2;
			//	selectedEntity = -1;
			//	ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
			//}
			//else {
			//for (int i = 0; i < entitiesArr.size(); i++) {
			//for (std::size_t i{}; i < assetsManager.getAssetCount<textureType>(); ++i) {
			for (std::unordered_map<std::string, textureType>::iterator i = texMap.begin(); i != texMap.end(); ++i) {
				bool isSelected = (texItemIndex == texCount);
				if (ImGui::Selectable((i->first).c_str(), isSelected)) {
					texItemIndex = texCount;  // Update the selected item	
					selectedTex = texCount;  // Save the selected item
					textureComponentType texComponentData{};
					texComponentData.textureName = i->first;
					if (selectedEntity != -1) {
						componentFactory.setComponent<textureComponentType>(selectedEntity, texComponentData);
					}
				}
				texCount++;


				if (isSelected ) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					
					
					
				}
			}

			ImGui::EndCombo();
		}

		const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& scriptClassMap = scriptEngineType::getInstance().getEntityClassesMap();
		//Selction for script
		if (ImGui::BeginCombo("Script", curScript.empty() ? "Select Script" : curScript.c_str())) {
			std::for_each(std::begin(scriptClassMap), std::end(scriptClassMap), [this](const std::pair<const std::string, std::unique_ptr<scriptClassType>>& scriptClass) {
				bool isSelected = !curScript.empty();
				if (ImGui::Selectable(scriptClass.first.c_str(), isSelected)) {
					curScript = scriptClass.first;
					if (selectedEntity != -1) {
						currentContext.getEditorContext().reloadScript = true;
						scriptComponentType scriptComponent{};
						scriptComponent.scriptName = scriptClass.first;
						componentFactory.setComponent<scriptComponentType>(selectedEntity, scriptComponent);
					}
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
				});
			ImGui::EndCombo();
		}

		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
		ImGui::Checkbox("is Grid?", &checkBox);

		if (checkBox && selectedEntity != -1) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);


		}
		else if (!checkBox && selectedEntity != -1) {
			boxCollider2DComponentType xBoxData;
			xBoxData.isGrid = checkBox;
			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, xBoxData);
		}
		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;

		// Create the ImGui Combo dropdown list
		if (selectedEntity) {
			currItemIndex = selectedEntity;
		}
		if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(selectedEntity)).c_str() : currItemIndex == -2? "Background" : "Select Object")) {
			if (ImGui::Selectable("Background", true)) {
				currItemIndex = -2;
				selectedEntity = -1;
				ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				for (int i = 0; i < 3; i++) {
					color[i] = bg[i];
				}
			}
			else {
				for (int i = 0; i < entitiesArr.size(); i++) {
					bool isSelected = (currItemIndex == entitiesArr[i]);
					if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
						currItemIndex = entitiesArr[i];  // Update the selected item
						selectedEntity = entitiesArr[i];  // Save the selected item
						selectedPrefab = -1;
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
		gui::end();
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




		pngDebug::output(str, 255, 100, 255);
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
