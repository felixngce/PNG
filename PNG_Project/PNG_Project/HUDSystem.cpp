/* Start Header
*****************************************************************/
/*!
\file   HUDSystem.cpp
\author Soo En Serene, s.enserene, 2301500
\par    s.enserene@digipen.edu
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
#include "Component.h"
#include <set>
#include "DragAndDrop.h"

namespace png
{

	//ALL STATIC DATA
	#define IM_MIN(A, B)            (((A) < (B)) ? (A) : (B))

	size_t HUDSystem::initialAudioCount;

	float HUDSystem::sfxVol;
	float HUDSystem::masterSFXVol;
	float HUDSystem::masterBGMVol;
	//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
	//static std::vector<std::size_t> prefabArr;
	int HUDSystem::selectedPrefab;
	int HUDSystem::prefabCount;

	int HUDSystem::entityCount;
	int HUDSystem::currItemIndex;
	int HUDSystem::texItemIndex;
	std::string HUDSystem::curScript;
	int HUDSystem::audioBGMItemIndex;
	int HUDSystem::audioSFXItemIndex;
	/*End Assets Explorer Here*/
	std::map<componentIDType, std::string> HUDSystem::components;
	std::vector<std::string> HUDSystem::texKeys;
	std::vector<std::string> HUDSystem::audioKeys;
	std::vector<std::string> HUDSystem::audioBGMKeys;
	int HUDSystem::texCount;
	int HUDSystem::audioSFXCount;
	int HUDSystem::audioBGMCount;
	int HUDSystem::selectedTex;
	int HUDSystem::selectedSFXAudio;
	int HUDSystem::selectedBGMAudio;
	//static int selectedPrefab = NO_ENTITY;
	bool HUDSystem::checkBox;
	std::vector<float> HUDSystem::extremeSizes;
	//ImGuiSliderFlags s = 3;
	float HUDSystem::scale[2];
	float HUDSystem::rot[1];
	float HUDSystem::pos[2];
	float HUDSystem::zComp;
	float HUDSystem::color[4];


	size_t HUDSystem::ssRowsVar;
	size_t HUDSystem::ssColumnsVar;
	float HUDSystem::animationSpeedVar;
	std::unordered_map<std::string, audioType> HUDSystem::audioBGMMap;

	std::unordered_map < std::string, png::textureType, std::hash<std::string>, std::equal_to < std::string>, std::allocator<std::pair<std::string const, textureType>>> HUDSystem::texMap;


	//const size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
	const size_t NO_ENTITY = 5001; // or any other value that represents "none"
	float bg[3];
	entityType HUDSystem::selectedEntity = NO_ENTITY;


	//std::string MatrixTests;
	//std::string VectorTests;
	static std::vector<std::size_t> entitiesArr{};
	static std::vector<prefabIDType> prefabArr{};
	char globalText[256];
	ImVec2 engineType::windowPos{ 0,0 };
	ImVec2 engineType::windowSize{ 0,0 };
	float HUDSystem::cachedCamInputWidth = 0.0f; // Cache for input width
	bool HUDSystem::recalculate = true;       // Trigger recalculation
	std::string HUDSystem::curRefEntity{};
	entityType HUDSystem::curRefEntityID{ NO_ENTITY };
	std::string HUDSystem::curNewRefEntity{};
	entityType HUDSystem::curNewRefEntityID{ NO_ENTITY };

	static bool deletionTrigger = false;
	static std::string itemToDelete;
	static bool popupOpened = false; // Track whether the popup was already opened

	static bool clipEditorOpen = false;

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
	struct ExampleSelectionWithDeletion : ImGuiSelectionBasicStorage
	{
		// Find which item should be Focused after deletion.
		// Call _before_ item submission. Retunr an index in the before-deletion item list, your item loop should call SetKeyboardFocusHere() on it.
		// The subsequent ApplyDeletionPostLoop() code will use it to apply Selection.
		// - We cannot provide this logic in core Dear ImGui because we don't have access to selection data.
		// - We don't actually manipulate the ImVector<> here, only in ApplyDeletionPostLoop(), but using similar API for consistency and flexibility.
		// - Important: Deletion only works if the underlying ImGuiID for your items are stable: aka not depend on their index, but on e.g. item id/ptr.
		// FIXME-MULTISELECT: Doesn't take account of the possibility focus target will be moved during deletion. Need refocus or scroll offset.
		int ApplyDeletionPreLoop(ImGuiMultiSelectIO* ms_io, int items_count)
		{
			if (Size == 0)
				return -1;

			// If focused item is not selected...
			const int focused_idx = (int)ms_io->NavIdItem;  // Index of currently focused item
			if (ms_io->NavIdSelected == false)  // This is merely a shortcut, == Contains(adapter->IndexToStorage(items, focused_idx))
			{
				ms_io->RangeSrcReset = true;    // Request to recover RangeSrc from NavId next frame. Would be ok to reset even when NavIdSelected==true, but it would take an extra frame to recover RangeSrc when deleting a selected item.
				return focused_idx;             // Request to focus same item after deletion.
			}

			// If focused item is selected: land on first unselected item after focused item.
			for (int idx = focused_idx + 1; idx < items_count; idx++)
				if (!Contains(GetStorageIdFromIndex(idx)))
					return idx;

			// If focused item is selected: otherwise return last unselected item before focused item.
			for (int idx = IM_MIN(focused_idx, items_count) - 1; idx >= 0; idx--)
				if (!Contains(GetStorageIdFromIndex(idx)))
					return idx;

			return -1;
		}
		template<typename ITEM_TYPE>
		void ApplyDeletionPostLoop(ImGuiMultiSelectIO* ms_io, ImVector<ITEM_TYPE>& items, int item_curr_idx_to_select)
		{
			// Rewrite item list (delete items) + convert old selection index (before deletion) to new selection index (after selection).
			// If NavId was not part of selection, we will stay on same item.
			ImVector<ITEM_TYPE> new_items;
			new_items.reserve(items.Size - Size);
			int item_next_idx_to_select = -1;
			for (int idx = 0; idx < items.Size; idx++)
			{
				if (!Contains(GetStorageIdFromIndex(idx)))
					new_items.push_back(items[idx]);
				if (item_curr_idx_to_select == idx)
					item_next_idx_to_select = new_items.Size - 1;
			}
			items.swap(new_items);

			// Update selection
			Clear();
			if (item_next_idx_to_select != -1 && ms_io->NavIdSelected)
				SetItemSelected(GetStorageIdFromIndex(item_next_idx_to_select), true);
		}
	};
	void DrawGraphBackground() {
		// Get the current window's position and size
		ImVec2 windowPos = ImGui::GetWindowPos();
		ImVec2 windowSize = ImGui::GetWindowSize();

		// Set the size of the grid cells and the spacing between them
		const float cellSize = 20.0f;  // Each grid cell size (smaller size for more cells)
		const int gridGroupSize = 10;  // 10x10 grid group (cells per group)
		const float lineWidth = 1.0f;  // Line thickness for both outer and inner lines

		// Get the draw list for the current window
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		// Background color (grey)
		ImU32 bgColor = IM_COL32(96, 92, 92, 255);  // Light grey background
		// Outer grid line color (black with full opacity)
		ImU32 outerLineColor = IM_COL32(0, 0, 0, 255);
		// Inner grid line color (faded black, reduced opacity)
		ImU32 innerLineColor = IM_COL32(0, 0, 0, 50);

		// Draw the background color for the entire window
		drawList->AddRectFilled(windowPos, ImVec2(windowPos.x + windowSize.x, windowPos.y + windowSize.y), bgColor);

		// Loop to draw the 10x10 grid groups (thicker lines for outer groups)
		for (float x = 0.0f; x < windowSize.x; x += cellSize * gridGroupSize) {
			for (float y = 0.0f; y < windowSize.y; y += cellSize * gridGroupSize) {
				// Draw the thicker outer black line that separates the groups (use outerLineColor)
				drawList->AddLine(ImVec2(windowPos.x + x, windowPos.y + y),
					ImVec2(windowPos.x + x, windowPos.y + y + windowSize.y),
					outerLineColor, lineWidth); // Vertical line

				drawList->AddLine(ImVec2(windowPos.x + x, windowPos.y + y),
					ImVec2(windowPos.x + x + windowSize.x, windowPos.y + y),
					outerLineColor, lineWidth); // Horizontal line
			}
		}

		// Loop to draw the thinner lines that separate individual cells (faded inner lines)
		for (float x = 0.0f; x < windowSize.x; x += cellSize) {
			for (float y = 0.0f; y < windowSize.y; y += cellSize) {
				// Draw the inner grid lines (use innerLineColor to make them more faded)
				drawList->AddLine(ImVec2(windowPos.x + x, windowPos.y + y),
					ImVec2(windowPos.x + x, windowPos.y + y + windowSize.y),
					innerLineColor, lineWidth); // Vertical line

				drawList->AddLine(ImVec2(windowPos.x + x, windowPos.y + y),
					ImVec2(windowPos.x + x + windowSize.x, windowPos.y + y),
					innerLineColor, lineWidth); // Horizontal line
			}
		}
	}

	void openAnimationClipEditor() {
		// This is a simple setup, you can extend it to include an actual animation clip editor UI
		ImGui::SetNextWindowSize(ImVec2(800, 400)); // Set the size of the animation clip editor window
		ImGui::Begin("Animation Clip Editor");

		// Display the name of the selected state
		//ImGui::Text("Editing animation for state: %s", selectedState.name.c_str());

		// Add a timeline for keyframes (dummy example)
		float timelineStart = 0.0f;
		float timelineEnd = 10.0f;
		ImGui::SliderFloat("Timeline", &timelineStart, 0.0f, 10.0f);

		// Display keyframes in the timeline (for now it's just a static list, replace with actual keyframes)
		ImGui::Text("Keyframes:");
		ImGui::Indent();
		for (int i = 0; i < 5; ++i) {
			ImGui::Text("Keyframe %d: %.2f", i, timelineStart + i);
		}
		ImGui::Unindent();

		// Add buttons for adding/removing keyframes
		if (ImGui::Button("Add Keyframe")) {
			// Add a keyframe at the current timeline position
			std::cout << "Adding keyframe at time: " << timelineStart << std::endl;
		}

		if (ImGui::Button("Remove Keyframe")) {
			// Remove the keyframe (if any)
			std::cout << "Removing keyframe at time: " << timelineStart << std::endl;
		}

		// You can extend this window with more controls to manipulate the animation, such as easing, duration, etc.

		ImGui::End();
	}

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

		sfxVol = 0.5;
		masterSFXVol = 0.5;
		masterBGMVol = 0.5;
		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
		//static std::vector<std::size_t> prefabArr;
		selectedPrefab = NO_ENTITY;
		prefabCount = 0;

		entityCount = 0;
		currItemIndex = NO_ENTITY;
		texItemIndex = NO_ENTITY;
		curScript = "";
		audioBGMItemIndex = NO_ENTITY;
		audioSFXItemIndex = NO_ENTITY;
		/*End Assets Explorer Here*/

		texCount = 0;
		audioSFXCount = 0;
		audioBGMCount = 0;
		selectedTex = 0;
		selectedSFXAudio = 0;
		selectedBGMAudio = 0;
		//static int selectedPrefab = NO_ENTITY;
		checkBox = false;
		extremeSizes = gui::getWindowSize();
		//ImGuiSliderFlags s = 3;
		//scale[2] = { 0, 0 };
		scale[0] = 0;
		scale[1] = 0;
		rot[0] = 0 ;

		pos[0] = 0;
		pos[1] = 0;
		
		color[0] = 0;
		color[1] = 0;
		color[2] = 0;
		color[3] = 0;

		ssRowsVar = 0;
		ssColumnsVar = 0;
		animationSpeedVar = {};
		///To be replaced
		components =  {			
			{png::componentIDType::kColor, "Color"},
			{png::componentIDType::kPosition, "Position"},
			{png::componentIDType::kXForm, "XForm"},
			{png::componentIDType::kVelocity, "Velocity"},
			{png::componentIDType::kXFormMatrix, "XFormMatrix"},
			{png::componentIDType::kTexture, "Texture"},
			{png::componentIDType::kSpriteSheet, "SpriteSheet"},
			{png::componentIDType::kBoxCollider2D, "BoxCollider2D"},
			{png::componentIDType::kScript, "Script"}
		};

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
		
		static std::string curAnimationController{};
		/*End Assets Explorer Here*/

		static float animationSpeedVar{};
		assetsManager.getFMODSystem();
		

		auto audioMap = assetsManager.getAllAssets<audioType>();
		initialAudioCount = countFilesInPath("../Extern/Assets/Audio/BGM") + countFilesInPath("../Extern/Assets/Audio/SFX");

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
		if (InputHandler::playTransitionAudio == true) {
			systemManager.playAudio("Meaning_BGM-1_Loop_A_120bpm");
			InputHandler::playTransitionAudio = false;
		}


		/*if (InputHandler::faded == true) {
			sceneManager.changeScene("Game_Libra_01");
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

		ImGui::SeparatorText("Run");
		///////////////////////////////////////////////////////////////////////////////////
		if (ImGui::Button("Play")) {
			if (currentContext.getSceneContext().currState() == testSceneStateType::kStop) {
				componentFactory.serializeAllEntity("buffer");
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
			HUDSystem::selectedEntity = NO_ENTITY;
		}
		/////////////////////////////////////////////////////////////////////////////////////

		/////// object hierachy and layering /////////
		/// TODO ///
		/*
		do the parent child file
		renaming of object
		*/

		ImGui::SeparatorText("Object Layer");

		// Temporary buffer for renaming
		static char renameBuffer[128] = ""; // buffer for renaming
		static int draggingIndex = -1; // variable for drag and drop reordering

		// Create the object list
		if (selectedEntity) {
			currItemIndex = static_cast<int>(selectedEntity);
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
		for (int i = 0; i < entitiesArr.size(); i++) {
			ImGui::PushID(i);
			bool isSelected = (currItemIndex == entitiesArr[i]);

			// display entity name
			if (ImGui::Selectable((objectsName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
				currItemIndex = static_cast<int>(entitiesArr[i]);  // Update the selected item
				selectedEntity = entitiesArr[i];  // Save the selected item
			}

			// Handle drag-and-drop reordering
			if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
				draggingIndex = i; // Start dragging this item

				// Provide drag payload (index of the dragged object)
				ImGui::SetDragDropPayload("ENTITY_REORDER", &i, sizeof(int));

				// Visual feedback during drag
				ImGui::Text(("Dragging: " + objectsName).c_str());
				ImGui::EndDragDropSource();
			}

			if (ImGui::BeginDragDropTarget()) {
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ENTITY_REORDER")) {
					int sourceIndex = *(const int*)payload->Data;

					// Swap the objects in the array
					std::swap(entitiesArr[sourceIndex], entitiesArr[i]);

					// Update selection index if necessary

					if (selectedEntity == entitiesArr[sourceIndex]) {
						selectedEntity = entitiesArr[i]; // Update to the new position of the swapped entity
					}
					else if (selectedEntity == entitiesArr[i]) {
						selectedEntity = entitiesArr[sourceIndex];
					}

					draggingIndex = -1; // Reset dragging state
				}
				ImGui::EndDragDropTarget();
			}

			ImGui::PopID();


			// rename the layer
			//for (int i = 0; i < objectsName.size(); ++i) {
			//	bool isSelected = (selectedEntity == i);

			//	// Display object name
			//	ImGui::Text((std::to_string(i) + ": " + objectsName[i]).c_str());
			//	ImGui::SameLine();

			//	// Select the object
			//	if (ImGui::Selectable(("Select##" + std::to_string(i)).c_str(), isSelected)) {
			//		selectedEntity = i;

			//		// Copy the current name into the buffer for editing
			//		strncpy(renameBuffer, objectsName[i].c_str(), sizeof(renameBuffer));
			//		renameBuffer[sizeof(renameBuffer) - 1] = '\0'; // Null-terminate the buffer
			//	}

			//	// If this object is selected, show an InputText for renaming
			//	if (isSelected) {
			//		ImGui::PushID(i); // Ensure unique ID for the input field
			//		if (ImGui::InputText("##Rename", renameBuffer, IM_ARRAYSIZE(renameBuffer),
			//			ImGuiInputTextFlags_EnterReturnsTrue)) {
			//			// Update the object's name when Enter is pressed
			//			objectsName[i] = std::string(renameBuffer);
			//		}
			//		ImGui::PopID();
			//	}
			//}




		}

		////////////////////////////////////////////////////////////////////
		gui::end();
		gui::begin("Text");
		gui::contentBrowserPanel s1; // Create an instance of the contentBrowserPanel
		if (!s1.getCurrSceneName().empty()) {
			strncpy_s(buf, sizeof(buf), s1.getCurrSceneName().c_str(), _TRUNCATE); // Safely copy and truncate if necessary
		}
		buf[sizeof(buf) - 1] = '\0'; // Ensure null-termination
		ImGui::InputTextWithHint("Text", "Add text here", globalText, 256);
		/*static bool add = false;
		add = ImGui::Button("Add Text");*/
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
						for (std::size_t i{}; i < componentFactory.getMaxEntity(); i++) {
							if (componentFactory.getEntityCount() == 0) {
								break;
							}
							if (componentFactory.entityIsActive(i)) {
								componentFactory.removeEntity(i);
							}
						}
						//componentFactory.removeEntity(HUDSystem::selectedEntity);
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
						//InputHandler::fade = false;

						/*for (int i = 0; i < 10; i++) {
						  systemManager.renderingSystem->drawFadeInOut();
						}*/

						// Remove the extension if a dot is found
						if (dotPosition != std::string::npos) {
							fileName = fileName.substr(0, dotPosition);
							std::string currSceneName = fileName;
						}
						HUDSystem::selectedEntity = NO_ENTITY;
						entitiesArr.clear();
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

		/*Animation Controller Editor starts here*/
		const std::unordered_map<std::string, controllerAssetType> controllerClassMap = assetsManager.getAllAssets<controllerAssetType>();
		if (componentFactory.hasComponent<animatorComponentType>(HUDSystem::selectedEntity)) {
		std::string controllerName = componentFactory.getComponentData<animatorComponentType>(HUDSystem::selectedEntity).controller;
		controllerAssetType selectedController = assetsManager.getAsset<controllerAssetType>(controllerName);
		ImVec2 ctrllerWindowSize = { 1000.f, 1000.f };
		ImGui::SetWindowSize(ctrllerWindowSize);
			ImGui::Begin("Animation Controller", nullptr);
			DrawGraphBackground();
			ImVec2 windowPos = ImGui::GetWindowPos();
			ImVec2 mousePos = ImGui::GetMousePos();
			std::cout << selectedController.states.size() << std::endl;
			for (size_t i = 0; i < selectedController.states.size(); i++) {

				auto& state = selectedController.states[i];
				ImVec2 statePos = { 50 + static_cast<float>(i) * 100 + windowPos.x, 50 +windowPos.y + static_cast<float>(i) * 100 + 50};
				// Draw the rectangle for the state
				ImVec2 statePos2{ statePos.x + 120, statePos.y + 40 };
				if (selectedController.states[i].name == selectedController.entryState)
					ImGui::GetWindowDrawList()->AddRectFilled(statePos, statePos2, IM_COL32(0, 255, 0, 255));
				else
					ImGui::GetWindowDrawList()->AddRectFilled(statePos, statePos2, IM_COL32(128, 128, 128, 255));

				// Draw the name of the state inside the rectangle
				ImGui::GetWindowDrawList()->AddText({statePos.x + 30, statePos.y + 10}, IM_COL32(0, 0, 0, 255), state.name.c_str());

				statePos = { 0,0 };

				if (ImGui::IsMouseClicked(0) && ImGui::IsMouseHoveringRect(statePos, statePos2)) {
					// This state was clicked, open the animation clip editor window for this state
					clipEditorOpen = true;

				}
			}
			// Draw arrows between the states
			for (size_t i = 0; i < selectedController.states.size() - 1; i++) {
				ImVec2 startPos = { 50 + static_cast<float>(i) * 100 + windowPos.x, 50 + windowPos.y + static_cast<float>(i) * 100 + 50 };               // Starting state position
				ImVec2 endPos = { 50 + static_cast<float>(i + 1) * 100 + windowPos.x, 50 + windowPos.y + static_cast<float>(i + 1) * 100 + 50 };             // Ending state position

				// Calculate the midpoint between the two states
				ImVec2 midStart = ImVec2(startPos.x + 60, startPos.y + 20);  // Center of the starting state
				ImVec2 midEnd = ImVec2(endPos.x + 60, endPos.y + 20);      // Center of the ending state

				// Draw a white line between the two states
				ImGui::GetWindowDrawList()->AddLine(midStart, midEnd, IM_COL32(255, 255, 255, 255), 2.0f);

				// Calculate the direction vector from midStart to midEnd
				ImVec2 direction = ImVec2(midEnd.x - midStart.x, midEnd.y - midStart.y);

				// Normalize the direction vector
				float length = sqrt(direction.x * direction.x + direction.y * direction.y);
				direction = ImVec2(direction.x / length, direction.y / length);

				// Perpendicular vector for the arrowhead
				ImVec2 perpendicular = ImVec2(-direction.y, direction.x);

				// Arrowhead size
				float arrowSize = 10.0f;

				// Calculate the positions of the arrowhead (perpendicular direction from the end of the line)
				ImVec2 arrowLeft = ImVec2(midEnd.x - direction.x * arrowSize + perpendicular.x * 5, midEnd.y - direction.y * arrowSize + perpendicular.y * 5);
				ImVec2 arrowRight = ImVec2(midEnd.x - direction.x * arrowSize - perpendicular.x * 5, midEnd.y - direction.y * arrowSize - perpendicular.y * 5);

				// Draw the arrowhead (filled triangle)
				ImGui::GetWindowDrawList()->AddTriangleFilled(midEnd, arrowLeft, arrowRight, IM_COL32(255, 255, 255, 255));
			}
			ImGui::End();

		}

		if (clipEditorOpen) {
			openAnimationClipEditor();
		}
	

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
			//ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused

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
		//bool node_open = ImGui::TreeNode("Node##1");
		//ImGui::SameLine(0.0f, 1.0f); 
		//bool node_open2 = node_open;
		//if (ImGui::SmallButton("Add Component##1")) {
		//	node_open2 = !node_open2;
		//}
		//if (node_open || node_open2)
		//{
		//	// Placeholder tree data
		//	for (int i = 0; i < 6; i++)
		//		ImGui::BulletText("%d.%s",i, "Component");
		//	ImGui::TreePop();
		//}

		if (ImGui::TreeNode("Add Components"))
		{
			// Options
			enum WidgetType { WidgetType_Selectable, WidgetType_TreeNode };
			static bool use_clipper = false;
			static bool use_deletion = false;
			static bool use_drag_drop = false;
			static bool show_in_table = false;
			static bool show_color_button = false;
			static ImGuiMultiSelectFlags flags = ImGuiMultiSelectFlags_ClearOnEscape | ImGuiMultiSelectFlags_BoxSelect1d;
			static WidgetType widget_type = WidgetType_Selectable;

			//if (ImGui::TreeNode("Options"))
			//{
			//	widget_type = WidgetType_Selectable; 
			//	ImGui::SameLine();
			//	//HelpMarker("TreeNode() is technically supported but... using this correctly is more complicated (you need some sort of linear/random access to your tree, which is suited to advanced trees setups already implementing filters and clipper. We will work toward simplifying and demoing this.\n\nFor now the tree demo is actually a little bit meaningless because it is an empty tree with only root nodes.");
			//	ImGui::Checkbox("Enable deletion", &use_deletion);
			//	ImGui::Checkbox("Enable drag & drop", &use_drag_drop);
			//	ImGui::Checkbox("Show in a table", &show_in_table);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_SingleSelect", &flags, ImGuiMultiSelectFlags_SingleSelect);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_NoSelectAll", &flags, ImGuiMultiSelectFlags_NoSelectAll);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_NoRangeSelect", &flags, ImGuiMultiSelectFlags_NoRangeSelect);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_NoAutoSelect", &flags, ImGuiMultiSelectFlags_NoAutoSelect);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_NoAutoClear", &flags, ImGuiMultiSelectFlags_NoAutoClear);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_NoAutoClearOnReselect", &flags, ImGuiMultiSelectFlags_NoAutoClearOnReselect);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_BoxSelect1d", &flags, ImGuiMultiSelectFlags_BoxSelect1d);/*
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_BoxSelect2d", &flags, ImGuiMultiSelectFlags_BoxSelect2d);
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_BoxSelectNoScroll", &flags, ImGuiMultiSelectFlags_BoxSelectNoScroll);*/
			//	ImGui::CheckboxFlags("ImGuiMultiSelectFlags_ClearOnEscape", &flags, ImGuiMultiSelectFlags_ClearOnEscape);
			//	/*ImGui::CheckboxFlags("ImGuiMultiSelectFlags_ClearOnClickVoid", &flags, ImGuiMultiSelectFlags_ClearOnClickVoid);
			//	if (ImGui::CheckboxFlags("ImGuiMultiSelectFlags_ScopeWindow", &flags, ImGuiMultiSelectFlags_ScopeWindow) && (flags & ImGuiMultiSelectFlags_ScopeWindow))
			//		flags &= ~ImGuiMultiSelectFlags_ScopeRect;
			//	if (ImGui::CheckboxFlags("ImGuiMultiSelectFlags_ScopeRect", &flags, ImGuiMultiSelectFlags_ScopeRect) && (flags & ImGuiMultiSelectFlags_ScopeRect))
			//		flags &= ~ImGuiMultiSelectFlags_ScopeWindow;*/
			///*	if (ImGui::CheckboxFlags("ImGuiMultiSelectFlags_SelectOnClick", &flags, ImGuiMultiSelectFlags_SelectOnClick) && (flags & ImGuiMultiSelectFlags_SelectOnClick))
			//		flags &= ~ImGuiMultiSelectFlags_SelectOnClickRelease;
			//	if (ImGui::CheckboxFlags("ImGuiMultiSelectFlags_SelectOnClickRelease", &flags, ImGuiMultiSelectFlags_SelectOnClickRelease) && (flags & ImGuiMultiSelectFlags_SelectOnClickRelease))
			//		flags &= ~ImGuiMultiSelectFlags_SelectOnClick;*/
			//	//ImGui::SameLine(); HelpMarker("Allow dragging an unselected item without altering selection.");
			//	ImGui::TreePop();
			//}

			// Initialize default list with 1000 items.
			// Use default selection.Adapter: Pass index to SetNextItemSelectionUserData(), store index in Selection
			static ImVector<int> items;
			static int items_next_id = 0;
			if (items_next_id == 0) { for (int n = 0; n < 10; n++) { items.push_back(items_next_id++); } }
			static ExampleSelectionWithDeletion selection;
			static bool request_deletion_from_menu = false; // Queue deletion triggered from context menu
			/*static const char* ExampleNames[] =
			{
				"Artichoke", "Arugula", "Asparagus", "Avocado", "Bamboo Shoots", "Bean Sprouts", "Beans", "Beet", "Belgian Endive", "Bell Pepper",
				"Bitter Gourd", "Bok Choy", "Broccoli", "Brussels Sprouts", "Burdock Root", "Cabbage", "Calabash", "Capers", "Carrot", "Cassava",
				"Cauliflower", "Celery", "Celery Root", "Celcuce", "Chayote", "Chinese Broccoli", "Corn", "Cucumber"
			};*/

			//< componentIDType(static_cast<componentIDType>(-1))
			//const char* ExampleNames;#
			std::vector <std::string> ExampleNames;
			for (std::map<componentIDType, std::string>::iterator i = components.begin(); i != components.end(); ++i) {
				ExampleNames.emplace_back(i->second);
			}
			ImGui::Text("Selection size: %d/%d", selection.Size, items.Size);

			const float items_height = (widget_type == WidgetType_TreeNode) ? ImGui::GetTextLineHeight() : ImGui::GetTextLineHeightWithSpacing();
			ImGui::SetNextWindowContentSize(ImVec2(0.0f, items.Size * items_height));
			if (ImGui::BeginChild("##Basket", ImVec2(-FLT_MIN, ImGui::GetFontSize() * 20), ImGuiChildFlags_FrameStyle | ImGuiChildFlags_ResizeY))
			{
				ImVec2 color_button_sz(ImGui::GetFontSize(), ImGui::GetFontSize());
				if (widget_type == WidgetType_TreeNode)
					ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 0.0f);

				ImGuiMultiSelectIO* ms_io = ImGui::BeginMultiSelect(flags, selection.Size, items.Size);
				selection.ApplyRequests(ms_io);

				const bool want_delete = (ImGui::Shortcut(ImGuiKey_Delete, ImGuiInputFlags_Repeat) && (selection.Size > 0)) || request_deletion_from_menu;
				const int item_curr_idx_to_focus = want_delete ? selection.ApplyDeletionPreLoop(ms_io, items.Size) : -1;
				request_deletion_from_menu = false;

				if (show_in_table)
				{
					if (widget_type == WidgetType_TreeNode)
						ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0.0f, 0.0f));
					ImGui::BeginTable("##Split", 2, ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_NoPadOuterX);
					ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 0.70f);
					ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 0.30f);
					//ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacingY, 0.0f);
				}

				ImGuiListClipper clipper;
				if (use_clipper)
				{
					clipper.Begin(items.Size);
					if (item_curr_idx_to_focus != -1)
						clipper.IncludeItemByIndex(item_curr_idx_to_focus); // Ensure focused item is not clipped.
					if (ms_io->RangeSrcItem != -1)
						clipper.IncludeItemByIndex((int)ms_io->RangeSrcItem); // Ensure RangeSrc item is not clipped.
				}

				while (!use_clipper || clipper.Step())
				{
					const int item_begin = use_clipper ? clipper.DisplayStart : 0;
					const int item_end = use_clipper ? clipper.DisplayEnd : items.Size;
					for (int n = item_begin; n < item_end; n++)
					{
						if (show_in_table)
							ImGui::TableNextColumn();

						const int item_id = items[n];
						//const char* item_category = ExampleNames[item_id % IM_ARRAYSIZE(ExampleNames)];
						const char* item_category = ExampleNames[item_id % ExampleNames.size()].c_str();
						//const char* item_category = ExampleNames[item_id].c_str();
						char label[64];
						//sprintf_s(label, "Object %05d: %s", item_id, item_category);
						sprintf_s(label, "%02d. %s Component", item_id, item_category);

						// IMPORTANT: for deletion refocus to work we need object ID to be stable,
						// aka not depend on their index in the list. Here we use our persistent item_id
						// instead of index to build a unique ID that will persist.
						// (If we used PushID(index) instead, focus wouldn't be restored correctly after deletion).
						ImGui::PushID(item_id);

		
						// Submit item
						bool item_is_selected = selection.Contains((ImGuiID)n);
						bool item_is_open = false;
						ImGui::SetNextItemSelectionUserData(n);
						if (widget_type == WidgetType_Selectable)
						{
							ImGui::Selectable(label, item_is_selected, ImGuiSelectableFlags_None);
							
						}
						else if (widget_type == WidgetType_TreeNode)
						{
							ImGuiTreeNodeFlags tree_node_flags = ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;
							if (item_is_selected)
								tree_node_flags |= ImGuiTreeNodeFlags_Selected;
							item_is_open = ImGui::TreeNodeEx(label, tree_node_flags);
						}
						
						//// Focus (for after deletion)
						//if (item_curr_idx_to_focus == n)
						//	ImGui::SetKeyboardFocusHere(-1);

						//// Drag and Drop
						//if (use_drag_drop && ImGui::BeginDragDropSource())
						//{
						//	// Create payload with full selection OR single unselected item.
						//	// (the later is only possible when using ImGuiMultiSelectFlags_SelectOnClickRelease)
						//	if (ImGui::GetDragDropPayload() == NULL)
						//	{
						//		ImVector<int> payload_items;
						//		void* it = NULL;
						//		ImGuiID id = 0;
						//		if (!item_is_selected)
						//			payload_items.push_back(item_id);
						//		else
						//			while (selection.GetNextSelectedItem(&it, &id))
						//				payload_items.push_back((int)id);
						//		ImGui::SetDragDropPayload("MULTISELECT_DEMO_ITEMS", payload_items.Data, (size_t)payload_items.size_in_bytes());
						//	}

						//	// Display payload content in tooltip
						//	const ImGuiPayload* payload = ImGui::GetDragDropPayload();
						//	const int* payload_items = (int*)payload->Data;
						//	const int payload_count = (int)payload->DataSize / (int)sizeof(int);
						//	if (payload_count == 1)
						//		ImGui::Text("Object %05d: %s", payload_items[0], ExampleNames[payload_items[0] % IM_ARRAYSIZE(ExampleNames)]);
						//	else
						//		ImGui::Text("Dragging %d objects", payload_count);

						//	ImGui::EndDragDropSource();
						//}

						if (widget_type == WidgetType_TreeNode && item_is_open)
							ImGui::TreePop();

						//// Right-click: context menu
						//if (ImGui::BeginPopupContextItem())
						//{
						//	ImGui::BeginDisabled(!use_deletion || selection.Size == 0);
						//	sprintf_s(label, "Delete %d item(s)###DeleteSelected", selection.Size);
						//	if (ImGui::Selectable(label))
						//		request_deletion_from_menu = true;
						//	ImGui::EndDisabled();
						//	ImGui::Selectable("Close");
						//	ImGui::EndPopup();
						//}

						// Demo content within a table
						if (show_in_table)
						{
							ImGui::TableNextColumn();
							ImGui::SetNextItemWidth(-FLT_MIN);
							ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
							ImGui::InputText("###NoLabel", (char*)(void*)item_category, strlen(item_category), ImGuiInputTextFlags_ReadOnly);
							ImGui::PopStyleVar();
						}

						ImGui::PopID();
					}
					if (!use_clipper)
						break;
				}
				//ImGui::SameLine();
				if (ImGui::Button("Add")) {
					//std::set<ImGuiID>selected = selection._Storage();
					///// FIGURE OUTT HOW TO ADD THE SELECTED TO A SET OF DATA HERE AND MANIPULATE THE SCREEN
					///// CURRENTLY THINKING TO ADD A VECTOR, ADD TO THE VECTOR IN SELECTION AND THEN WHEN THIS IS PRESSED, ADD TO ANOTHER LIST. 
					///// SINCE EVERY ENTITY HAS A COMPONENT LIST, IT WILL BE QUITE EXPENSIVE.
					///// BUT SINCE IT GOES THROUGH LESS COMPUTATION FOR WHATEVER IT DOESNT NEED MAYBE IT WILL BE LESS. 
					///// WILL HAVE TO CHANGE THE WAY DATA IS RETRIEVED AND DISPLAYED (SAVE THINGS)
				}
				if (show_in_table)
				{
					ImGui::EndTable();
					if (widget_type == WidgetType_TreeNode)
						ImGui::PopStyleVar();
				}

				// Apply multi-select requests
				ms_io = ImGui::EndMultiSelect();
				selection.ApplyRequests(ms_io);
			/*	if (want_delete)
					selection.ApplyDeletionPostLoop(ms_io, items, item_curr_idx_to_focus);*/

				if (widget_type == WidgetType_TreeNode)
					ImGui::PopStyleVar();
			}
			ImGui::EndChild();
			ImGui::TreePop();
		}
		

		HUDSystem::cameraFn(camera);
		ImGui::SeparatorText("Settings");
		 
		HUDSystem::rotationFn();
		
		/// <summary>
		/// COLOR PICKER FOR BACKGROUND & OBJECTS (IF TEXTURE COLOR IS MODIFIABLE)
		/// </summary>
		//ImGui::ColorPicker4("Color Picker", color);
		HUDSystem::positionFn();
		

		/// <summary>
		/// SCALE, ROTATE & TRANSLATE SLIDERS OF TEXTURE/OBJECT
		/// </summary>
		HUDSystem::scaleFn();
		
		ImGui::PopItemWidth();
		//Removed (?)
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
		
		HUDSystem::textureFn();

		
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

		HUDSystem::scriptFn();


		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
		HUDSystem::gridFn();
		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;

		// Create the ImGui Combo dropdown list
		if (HUDSystem::selectedEntity) {
			currItemIndex = static_cast<int>(HUDSystem::selectedEntity);
		}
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

		ImGui::SeparatorText("Animator");
		//Selction for animation controller
		if (ImGui::BeginCombo("Controller", curAnimationController.empty() ? "Select Controller" : curAnimationController.c_str())) {
			std::for_each(std::begin(controllerClassMap), std::end(controllerClassMap), [this](const std::pair<const std::string, controllerAssetType>& controllerClass) {
				bool isSelected = !curAnimationController.empty();
				if (ImGui::Selectable(controllerClass.first.c_str(), isSelected)) {
					//std::cout << controllerClass.second.controllerName << std::endl;
					//std::cout << controllerClass.second.entryState << std::endl;
					//std::for_each(controllerClass.second.parameters.begin(), controllerClass.second.parameters.end(), [this](const parameterControllerType& parameter) {
					//	std::cout << parameter.name << std::endl;
					//	std::cout << parameter.type << std::endl;
					//	std::cout << parameter.defaultValue << std::endl;
					//	});
					//std::cout << "Loop:" << std::endl;
					//std::for_each(controllerClass.second.states.begin(), controllerClass.second.states.end(), [this](const stateControllerType& state) {
					//	std::cout << state.name << std::endl;
					//	std::cout << state.animationClip << std::endl;
					//	std::cout << state.loop << std::endl;
					//	std::for_each(state.transitions.begin(), state.transitions.end(), [this](const transitionControllerType& transition) {
					//		std::cout << transition.toState << std::endl;
					//		std::cout << transition.exitTime << std::endl;
					//		std::cout << transition.transitionDuration << std::endl;
					//		std::for_each(transition.conditions.begin(), transition.conditions.end(), [this](const conditionsControllerType& condition) {
					//			std::cout << condition.parameter << std::endl;
					//			std::cout << condition.comparison << std::endl;
					//			std::cout << condition.value << std::endl;
					//			});
					//		});
					//	});
					curAnimationController = controllerClass.first;
					if (HUDSystem::selectedEntity != NO_ENTITY) {
						animatorComponentType animatorComponent{};
						animatorComponent.controller = controllerClass.first;
						componentFactory.setComponent<animatorComponentType>(HUDSystem::selectedEntity, animatorComponent);
					}
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
				});
			ImGui::EndCombo();
		}

		//componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);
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

	void HUDSystem::rotationFn() {

		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				xformComponentType xformData;
				xformData.rotation = rot[0];
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				componentFactory.setComponent<xformComponentType>(HUDSystem::selectedEntity, xformData);
			}
		}

	}
	void HUDSystem::positionFn() {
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

	}
	void HUDSystem::scaleFn() {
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

	}
	void HUDSystem::cameraFn(Camera& camera) {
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

	}
	void HUDSystem::textureFn() {

		// Load all texture assets for material
		texMap = assetsManager.getAllAssets<textureType>();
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


	}
	void HUDSystem::gridFn() {
		ImGui::Checkbox("is Grid?", &checkBox);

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
	}
	void HUDSystem::scriptFn() {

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
//				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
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