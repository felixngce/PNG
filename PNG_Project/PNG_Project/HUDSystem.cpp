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
#include "Component.h"
#include <set>
#include "DragAndDrop.h"
#include "iostream"
#include <cstdio>  // For snprintf
#include <random> // For adding States
#include <algorithm>

namespace png
{

	//ALL STATIC DATA
	#define IM_MIN(A, B)            (((A) < (B)) ? (A) : (B))

	size_t HUDSystem::initialAudioCount = 0;
	size_t HUDSystem::initialTextureCount = 0;
	size_t HUDSystem::initialFontCount = 0;
	size_t HUDSystem::initialSpriteCount = 0;

	float HUDSystem::sfxVol;
	float HUDSystem::masterSFXVol;
	float HUDSystem::masterBGMVol;
	//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
	//static std::vector<std::size_t> prefabArr;
	int HUDSystem::selectedPrefab;
	int HUDSystem::prefabCount;

	int HUDSystem::entityCount;
	entityType HUDSystem::currItemIndex;
	int HUDSystem::texItemIndex;
	int HUDSystem::spriteIndex;
	std::string HUDSystem::curScript;
	int HUDSystem::audioBGMItemIndex;
	int HUDSystem::audioSFXItemIndex;
	/*End Assets Explorer Here*/
	std::map<componentIDType, std::string> HUDSystem::components;
	std::vector<std::string> HUDSystem::selectedComponents;
	std::vector<std::string> HUDSystem::texKeys;
	std::vector<std::string> HUDSystem::spriteKeys;
	std::vector<std::string> HUDSystem::fontPaths;
	std::vector<std::string> HUDSystem::audioKeys;
	std::vector<std::string> HUDSystem::audioBGMKeys;
	int HUDSystem::texCount;
	int HUDSystem::spriteCount;
	int HUDSystem::audioSFXCount;
	int HUDSystem::audioBGMCount;
	int HUDSystem::selectedTex;
	int HUDSystem::selectedSprite;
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

	// Temporary buffer for renaming object
	char HUDSystem::renameBuffer[128] = ""; // buffer for renaming
	int HUDSystem::draggingIndex = -1;		// variable for drag and drop reordering
	int HUDSystem::renamingIndex = -1;		// to track the object being renamed
	int HUDSystem::newEntityID = 0;         // ID counter for new objects

	//static std::unordered_map<std::string, audioType> audioBGMMap{};
	std::unordered_map<std::string, textureType> HUDSystem::textureMap{};
	//static std::vector<std::string> objectNames;
	std::unordered_map<entityType, std::string> HUDSystem::objectNames;

	float HUDSystem::timelineStart = 0.0f;
	float HUDSystem::timelineEnd = 10.0f;

	size_t HUDSystem::ssRowsVar;
	size_t HUDSystem::ssColumnsVar;
	float HUDSystem::animationSpeedVar;
	std::unordered_map<std::string, audioType> HUDSystem::audioBGMMap;
	std::unordered_map<std::string, spriteSheetType> HUDSystem::spriteMap;

	std::unordered_map < std::string, png::textureType, std::hash<std::string>, std::equal_to < std::string>, std::allocator<std::pair<std::string const, textureType>>> HUDSystem::texMap;
	static std::unordered_map<std::string, animationClipAssetType> clipAssets;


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
	float globalRed = 0.847f;
	float globalGreen = 0.729f;
	float globalBlue = 0.463f;
	float globalAlpha = 1.f;
	float globalX = -0.98f;
	float globalY = -0.85f;
	bool globalEnable = false;
	char globalFps[16];


	ImVec2 engineType::windowPos{ 0,0 };
	ImVec2 engineType::windowSize{ 0,0 };
	float HUDSystem::cachedCamInputWidth = 0.0f; // Cache for input width
	bool HUDSystem::recalculate = true;       // Trigger recalculation
	std::string HUDSystem::curRefEntity{};
	entityType HUDSystem::curRefEntityID{ NO_ENTITY };
	std::string HUDSystem::curNewRefEntity{};
	entityType HUDSystem::curNewRefEntityID{ NO_ENTITY };

	static bool deletionTrigger = false;
	static bool deletionTriggerTextureInUse = false;
	static std::string itemToDelete;
	static bool popupOpened = false; // Track whether the popup was already opened
	static bool popupOpenedTextureInUse = false; // Track whether the popup was already opened
	static std::vector<entityType> entitiesToUpdate;
	static std::unordered_map<std::string, controllerAssetType> controllerClassMap;

	// Global variable to track popup state
	bool showUnhandledAssetPopup = false;
	std::string unhandledAssetName;

	static bool clipEditorOpen = false;
	std::string HUDSystem::curAnimationController{};


	static int item_current = 1;  // Set to default font index (0 for the first font)
	int fontSize = 48;
	//const char* fontPaths[] = {
	//	"../Extern/Assets/Font/BrawlerRegular.ttf",
	//	"../Extern/Assets/Font/Brawler-Bold.ttf",
	//	 "../Extern/Assets/Font/OpenSans-Regular.ttf",
	//	  "../Extern/Assets/Font/OpenSans-Bold.ttf",
	//	 "../Extern/Assets/Font/Libra.ttf"
	//};
	// 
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
	void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
		(void)window;
		(void)mods;
		(void)scancode;
		if (key == GLFW_KEY_Q && action == GLFW_PRESS) {
			globalEnable = !globalEnable; // Toggles between true and false
		}
	}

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

	void HUDSystem::openAnimationClipEditor(const stateControllerType& selectedState) {

		const std::unordered_map<std::string,spriteSheetType> spriteSheetsMap = assetsManager.getAllAssets<spriteSheetType>();

		for (auto& i : spriteSheetsMap) {
			std::cout << "SpriteSheet: " << i.first << std::endl;
			std::cout << "Name is: " << i.second.spriteSheetName << std::endl << std::endl;
		}


		// This is a simple setup, you can extend it to include an actual animation clip editor UI
		ImGui::SetNextWindowSize(ImVec2(800, 400)); // Set the size of the animation clip editor window
		ImGui::Begin("Animation Clip Editor");




		//animationClipAssetType currClipData = assetsManager.getAsset<animationClipAssetType>(selectedState.animationClip);
		animationClipAssetType& currClipData = clipAssets[selectedState.animationClip];
		spriteSheetType currSpriteSheet;
		auto it = spriteSheetsMap.find(currClipData.spriteSheetName);
		if (it != spriteSheetsMap.end()) {
			currSpriteSheet = it->second;
		}
		else {
			currSpriteSheet = spriteSheetsMap.at("Test_SS1");
		}
		std::cout << "curr ssName: " << currSpriteSheet.spriteSheetName << std::endl;
		static int ssIndex = -1;
		// Example dropdowns in the sidebar
		if (ImGui::BeginCombo("State Select", ssIndex >= 0 ?currSpriteSheet.spriteSheetName.c_str() : "Select SpriteSheet")) {
			int i = 0;
			for (const auto& pair : spriteSheetsMap) {
				bool isSelected = (i == ssIndex);
				if (ImGui::Selectable(pair.first.c_str(), isSelected)) {
					ssIndex = i;
					currSpriteSheet = pair.second;
					currClipData.spriteSheetName = pair.first;
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();
				}
				i++;
			}

			ImGui::EndCombo();
		}


		ImGui::InputFloat("##Duration", &currClipData.duration, 0.1f, 0.1f, "%.1f");
		ImGui::SameLine();
		ImGui::Text("Total Duration");







		//std::cout << "Clip ssName and duration: " << currClipData.spriteSheetName << " " << currClipData.duration << std::endl;
		//for (auto& i : currClipData.events) {
		//	std::cout << "Event: " << i.functionName << " " << i.time << " " << i.type << std::endl;
		//}
		//for (auto& i : currClipData.spriteMap) {
		//	std::cout << "Sprite Data: " << i.first << " " << i.second.first << " " << i.second.second << std::endl;
		//}
		// Display the name of the selected state
		//ImGui::Text("Editing animation for state: %s", selectedState.name.c_str());

		// Add a timeline for keyframes (dummy example)
		
		//ImGui::SliderFloat("Timeline", &timelineStart, 0.0f, 10.0f);

		//// Display keyframes in the timeline (for now it's just a static list, replace with actual keyframes)
		//ImGui::Text("Keyframes:");
		//static std::vector<float> timelineStartVec{};
		//static std::vector<float> timelineEndVec{};
		//ImGui::Indent();
		///*for (int i = 0; i < 5; ++i) {
		//	ImGui::Text("Keyframe %d: %.2f", i, timelineStart + i);
		//}*/
		//for (int i = 0; i < timelineStartVec.size(); i++) {
		//	ImGui::Text("Keyframe %.2f: %.2f", timelineStartVec[i], timelineStartVec[i] + 1);
		//}
		//ImGui::Unindent();

		//// Add buttons for adding/removing keyframes
		//if (ImGui::Button("Add Keyframe")) {
		//	// Add a keyframe at the current timeline position
		//	std::cout << "Adding keyframe at time: " << timelineStart << std::endl;
		//	timelineStartVec.push_back(timelineStart);
		//}

		//if (ImGui::Button("Remove Keyframe")) {
		//	// Remove the keyframe (if any)
		//	std::cout << "Removing keyframe at time: " << timelineStart << std::endl;
		//	auto key = std::find(timelineStartVec.begin(), timelineStartVec.end(), timelineStart);
		//	if(key!= timelineStartVec.end())
		//	timelineStartVec.erase(key);
		//	else {
		//		std::cout << "Keyframe unfound" << std::endl;
		//	}
		//}

		//// Bar representing total clip duration
		//ImGui::PushID("ClipBar");
		//ImVec2 editorPos = ImGui::GetCursorScreenPos();
		//float editorWidth = ImGui::GetContentRegionAvail().x;

		//// Draw the clip bar (a white rectangle)
		//ImDrawList* draw_list = ImGui::GetWindowDrawList();
		//draw_list->AddRectFilled(editorPos, ImVec2(editorPos.x + editorWidth, editorPos.y + 50), IM_COL32(255, 255, 255, 255));

		//// Draw frames as small lines/icons
		//for (auto& frame : frames) {
		//	float frameStart = frame.startTime / totalDuration * editorWidth;
		//	float frameEnd = frame.endTime / totalDuration * editorWidth;
		//	float frameWidth = frameEnd - frameStart;

		//	// Represent each frame as a small line (or icon)
		//	draw_list->AddLine(
		//		ImVec2(editorPos.x + frameStart, editorPos.y + 25),
		//		ImVec2(editorPos.x + frameEnd, editorPos.y + 25),
		//		IM_COL32(0, 255, 0, 255), 2.0f); // Line color and thickness
		//}

		//// Allow user to adjust frame durations by dragging the lines
		//ImVec2 mousePos = ImGui::GetIO().MousePos;
		//for (size_t i = 0; i < frames.size(); ++i) {
		//	Frame& frame = frames[i];

		//	float frameStart = frame.startTime / totalDuration * editorWidth;
		//	float frameEnd = frame.endTime / totalDuration * editorWidth;
		//	float frameWidth = frameEnd - frameStart;

		//	// Create draggable points (or a small line) for each frame
		//	ImGui::SetCursorScreenPos(ImVec2(editorPos.x + frameStart - 5, editorPos.y)); // Start position
		//	if (ImGui::InvisibleButton("##frameStart", ImVec2(10, 50))) {
		//		if (ImGui::IsMouseDragging(0)) {
		//			float delta = ImGui::GetIO().MouseDelta.x;
		//			frame.startTime += delta / editorWidth * totalDuration;
		//			frame.startTime = std::max(0.0f, frame.startTime); // Prevent negative time
		//			frame.duration = frame.endTime - frame.startTime; // Adjust duration based on new start time
		//		}
		//	}

		//	ImGui::SetCursorScreenPos(ImVec2(editorPos.x + frameEnd - 5, editorPos.y)); // End position
		//	if (ImGui::InvisibleButton("##frameEnd", ImVec2(10, 50))) {
		//		if (ImGui::IsMouseDragging(0)) {
		//			float delta = ImGui::GetIO().MouseDelta.x;
		//			frame.endTime += delta / editorWidth * totalDuration;
		//			frame.endTime = std::max(frame.startTime + 0.1f, frame.endTime); // Prevent end before start
		//			frame.duration = frame.endTime - frame.startTime; // Adjust duration
		//		}
		//	}

		//	// Draw the start and end markers (optional, you could use small icons instead of circles)
		//	draw_list->AddCircleFilled(ImVec2(editorPos.x + frameStart, editorPos.y + 25), 5.0f, IM_COL32(255, 0, 0, 255)); // Start marker
		//	draw_list->AddCircleFilled(ImVec2(editorPos.x + frameEnd, editorPos.y + 25), 5.0f, IM_COL32(0, 0, 255, 255)); // End marker
		//}

		//// Add a new frame button
		//if (ImGui::Button("Add Frame")) {
		//	if (!frames.empty()) {
		//		// Add a new frame based on the last frame's end time
		//		float newStartTime = frames.back().endTime;
		//		frames.push_back({ newStartTime, newStartTime + 1.0f, 1.0f });
		//		totalDuration = frames.back().endTime; // Update total duration
		//	}
		//	else {
		//		frames.push_back({ 0.0f, 1.0f, 1.0f });
		//		totalDuration = 1.0f;
		//	}
		//}

		//// Update total duration
		//if (!frames.empty()) {
		//	totalDuration = frames.back().endTime;
		//}

		//ImGui::PopID();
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
		spriteCount = 0;
		spriteIndex = 0;
		audioSFXCount = 0;
		audioBGMCount = 0;
		selectedTex = 0;
		selectedSprite = 0;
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

		controllerClassMap = assetsManager.getAllAssets<controllerAssetType>();

		clipAssets = assetsManager.getAllAssets<animationClipAssetType>();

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
			{png::componentIDType::kScript, "Script"},
			{png::componentIDType::kName, "Name"},
			{ png::componentIDType::kAnimator, "Animator" },
			{png::componentIDType::kText, "Text"}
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
		(void)camera;
		////Update the entitiesArr every loop here
		entitiesArr.clear();

		for (entityType i{}; i < componentFactory.getMaxEntity(); ++i) {
			if (componentFactory.entityIsActive(i)) {
				entitiesArr.emplace_back(i);
			}
			if (entityCount == componentFactory.getEntityCount()) {
				std::cout << "Hit" << '\n';
				break;
			}
		}



		




		commandManager.update();

		//static std::unordered_map<std::string, audioType> audioBGMMap{};
		//static std::vector<std::string> objectNames;
		//static std::unordered_map<entityType, std::string> objectNameMap{};
		
		auto audioMap = assetsManager.getAllAssets<audioType>();
		auto textMap = assetsManager.getAllAssets<textureType>();
		auto fontfileMap = assetsManager.getAllAssets<fontType>();

		initialAudioCount = countFilesInPath("../Extern/Assets/Audio/BGM") + countFilesInPath("../Extern/Assets/Audio/SFX");
		initialTextureCount = countFilesInPath("../Extern/Assets/Sprites");
		initialFontCount = countFilesInPath("../Extern/Assets/Font");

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
		if (initialFontCount != assetsManager.getAssetCount<fontType>()) {
			assetsManager.deleteAllFontAssets();
			assetsManager.loadAllAssets<fontType>();
			// Recalculate the texture count after reloading
			initialFontCount = assetsManager.getAssetCount<fontType>();

			// UPDATE
			/*fontCount = 0;*/
			/*fontPaths.clear();*/
			//fontfileMap.clear();
			fontfileMap = assetsManager.getAllAssets<fontType>();

			//std::cout << "font map: " << fontfileMap.size() << '\n';
			for (std::unordered_map<std::string, fontType>::iterator i = fontfileMap.begin(); i != fontfileMap.end() && (texCount) < assetsManager.getAssetCount<fontType>(); ++i) {
				//fontMap.insert({ i->first, i->second });
				//fontKeys.emplace_back(i->first);
				//fontCount++;
				//std::cout << "text count: " << fontCount << '\n';
				////add texture map

			}
			selectedTex = NO_ENTITY;
		}
		
		if (initialSpriteCount != assetsManager.getAssetCount<spriteSheetType>()) {
			//assetsManager.deleteAllSpriteAssets();
			//assetsManager.loadAllAssets<spriteSheetType>();
			// Recalculate the texture count after reloading
			initialSpriteCount = assetsManager.getAssetCount<spriteSheetType>();

			//std::cout << "font map: " << fontfileMap.size() << '\n';
			// Load all texture assets for material
			spriteMap = assetsManager.getAllAssets<spriteSheetType>();
			if (spriteKeys.size() == 0) {
				for (std::unordered_map<std::string, spriteSheetType>::iterator i = spriteMap.begin(); i != spriteMap.end(); ++i) {
					spriteKeys.emplace_back(i->first);
					//spriteCount++;
				}
			}


			selectedSprite = NO_ENTITY;
		}
		
		static bool isFontLoaded = false;
		if (!isFontLoaded) {
			std::unordered_map<std::string, fontType>fontPathMap = assetsManager.getAllAssets<fontType>();
			for (std::unordered_map<std::string, fontType>::iterator asset = fontPathMap.begin(); asset != fontPathMap.end(); ++asset) {
				fontPaths.emplace_back(asset->first);

				std::string pathfile = "../Extern/Assets/Font/" + asset->first + ".ttf";
				if (FontRenderer::ReloadFont(pathfile, fontSize, 27)) {
					isFontLoaded = true; // Mark font as loaded
				}
			}
			/*for_each(std::begin(fontPathMap), std::end(fontPathMap), [&](const std::pair<std::string, fontType>& asset) {


			});*/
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
#ifdef ENABLE_EDITOR

		gui::load();

		ImGui::Begin("Dockspace", nullptr, (ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize));
		ImVec2 availableSize = currentContext.getEditorContext().getAvailableSize();
		ImVec2 screenPos = currentContext.getEditorContext().getWindowPosition();

		// Query the framebuffer size
		GLint viewport[4];
		glGetIntegerv(GL_VIEWPORT, viewport);
		availableSize = ImVec2(viewport[2] / 2.f, viewport[3] / 2.f);

		InputHandler::isMouseInScreen(screenPos, availableSize); // Update scene mouse position
#else
		InputHandler::isMouseInScreen(window); // Update scene mouse position
#endif
		//ImTextureID texID = (void*)(intptr_t)currentContext.getEditorContext().gameTextureID;
		
#ifdef ENABLE_EDITOR
		ImTextureID texID = (void*)(intptr_t)currentContext.getEditorContext().gameTextureID;
		// Render the texture at the framebuffer's size
		ImGui::Image(texID, availableSize);


		// Check if mouse is in the screen, print the x and y coordinates

		// Check if mouse is in the screen, print the x and y coordinates

#else

#endif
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
#ifdef ENABLE_EDITOR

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
					fileNameScene = fileNameScene.substr(0, fileNameScene.find_last_of("."));
					std::cout << "Loading Scene: " << fileNameScene << std::endl;
					/*entitiesArr.clear();
					objectNames.clear();
					componentFactory.deserializeAllEntity(droppedFile);
					std::cout << "Scene Loaded: " << droppedFile << std::endl; */
					sceneManager.activateChangeScene(fileNameScene);
					std::cout << "Scene Loaded: " << fileNameScene << std::endl;

					
				}
				
				else if (droppedFile.find("Prefab") != std::string::npos) {
					std::string fileNameScene = droppedFile.substr(droppedFile.find_last_of("\\") + 1);
					fileNameScene = fileNameScene.substr(0, fileNameScene.find_last_of("."));
					std::cout << "fileNameScene: " << fileNameScene << std::endl;
					std::cout << "Instantiating Prefab: " << fileNameScene << std::endl;
					newEntityID = static_cast<int>(entitiesArr.size());
					entitiesArr.push_back(newEntityID);

					std::string newObjectName = "GameObject" + std::to_string(newEntityID);
					/*objectNames.push_back(newObjectName);*/
					objectNames[newEntityID] = newObjectName;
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
		static char buf[64];
		std::string sceneName{};
		//To fix:dynamicaaly change the prompt when change scene
		if (currentContextType::getInstance().getEditorContext().reloadIndex) {
			sceneName = sceneManager.getCurrentScene();
			strncpy_s(buf, sizeof(buf), sceneName.c_str(), _TRUNCATE);
		}
		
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
				currentContextType::getInstance().getEditorContext().reloadScript = true;
			}

			currentContext.getSceneContext().setState(testSceneStateType::kPlay);
			HUDSystem::selectedEntity = NO_ENTITY;
		}
		ImGui::SameLine();
		if (ImGui::Button("Pause")) {
			currentContext.getSceneContext().setState(testSceneStateType::kPause);
		}
		ImGui::SameLine();
		if (ImGui::Button("Stop")) {
			entitiesArr.clear();
			objectNames.clear();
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


		//for (std::size_t i{}; entitiesArr.size() < componentFactory.getEntityCount() && i < componentFactory.getMaxEntity(); ++i) {
		//	//if (!componentFactory.isPrefab(i) && (componentFactory.getSignature(i)) == 1 ) {
		//	if (std::count(entitiesArr.begin(), entitiesArr.end(), i) <= 0 && componentFactory.entityIsActive(i)) {
		//		//(componentFactory.isEntity(i))
		//		entityCount++;
		//		entitiesArr.emplace_back(i);
		//	}


		//	if (entityCount == componentFactory.getEntityCount()) {
		//		break;
		//	}
		//}
		for (prefabIDType i{}; i < componentFactory.getPrefabCount(); ++i) {
			prefabArr.emplace_back(i);
		}
		/////////////////////////////////////////////////////////////////////////////////////

		/////// object hierachy and layering /////////
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12.0f, 12.0f)); // Custom spacing
															// default is 8.0f, 4.0f

		
		
		ImGui::SeparatorText("Object Layer");

		// Ensure objectNames matches entitiesArr size
		// so we can add object
		
 		for (int l = 0; objectNames.size() < entitiesArr.size() ; l++) {
			if (componentFactory.entityIsActive(l)) {
				if (componentFactory.hasComponent<nameComponentType>(l)) {
					std::string h = componentFactory.getComponentData<nameComponentType>(l).name;
					if (h.empty()) {
						h = "Object" + std::to_string(l);
					}
					objectNames[l] = std::to_string(l) + ". " + h;
				}
				else {
					objectNames[l] ="Object" + std::to_string(l);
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
		/*if (ImGui::Selectable("Background", currItemIndex == -2)) {
			currItemIndex = -2;
			selectedEntity = NO_ENTITY;
			for (int i = 0; i < 3; i++) {
				color[i] = bg[i];
			}
		}*/


		// Display the list of entities
		//std::string objectsName = "GameObject"; // string name
	
		//if (objectNames.empty()) {
		//	for (int i = 0; i < entitiesArr.size(); i++) {
		//		//objectNames.push_back(objectsName + std::to_string(entitiesArr[i]));
		//		std::string name = objectNames[i];
		//		nameComponentType nameComponent;
		//		nameComponent.name = name;
		//		componentFactory.setComponent<nameComponentType>(i, nameComponent);
		//	}
		//}

		for (entityType entityID : entitiesArr) {
			if (objectNames.find(entityID) == objectNames.end()) {
				objectNames[entityID] = "Object" + std::to_string(entityID);

				// Update the component system
				nameComponentType nameComponent;
				nameComponent.name = objectNames[entityID];
				componentFactory.setComponent<nameComponentType>(entityID, nameComponent);
			}
		}
		
		for (int i = 0; i < entitiesArr.size(); i++) {
			entityType entityID = entitiesArr[i];
			ImGui::PushID(static_cast<int>(entityID));
			bool isSelected = (currItemIndex == entityID);

			std::string entityName = objectNames[entityID]; // fetch name using Entity ID
			
			// display entity name
			if (ImGui::Selectable(entityName.c_str(), isSelected)) {
				currItemIndex = entityID;  // Update the selected item
				selectedEntity = entityID;  // Save the selected item
			}

			// Handle drag-and-drop reordering
			if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
				draggingIndex = static_cast<int>(entityID); // Start dragging this item

				// Provide drag payload (index of the dragged object)
				ImGui::SetDragDropPayload("ENTITY_REORDER", &entityID, sizeof(int));

				// Visual feedback during drag
				ImGui::Text(("Dragging: " + entityName).c_str());
				ImGui::EndDragDropSource();
			}

			if (ImGui::BeginDragDropTarget()) {
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ENTITY_REORDER")) {
					int sourceID = *(const int*)payload->Data;

					// Swap the objects in the array
					//std::swap(entitiesArr[sourceIndex], entitiesArr[i]);
					std::swap(objectNames[sourceID], objectNames[entityID]);

					// Update selection index if necessary

					if (selectedEntity == sourceID) {
						selectedEntity = entityID; // Update to the new position of the swapped entity
					}
					/*else if (selectedEntity == entitiesArr[i]) {
						selectedEntity = entitiesArr[sourceIndex];
					}*/

					draggingIndex = static_cast<int>(SIZE_MAX); // Reset dragging state
				}
				ImGui::EndDragDropTarget();
			}

			ImGui::PopID();


		}
		


		ImGui::PopStyleVar(); // Restore original spacing

		////////////////////////////////////////////////////////////////////
		gui::end();
		/*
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
		*/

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


		//Start Of Assets Explorer
		if (currentContextType::getInstance().getSceneContext().currState() == testSceneStateType::kStop) {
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
								sceneManager.activateChangeScene(currSceneName);
								commandManager.resetCommandHistory();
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
					std::string currentfile = relativePathString.substr(relativePathString.find_last_of("\\") + 1);
					itemToDelete = currentfile.substr(0, currentfile.find_last_of("."));

					// Set up the delete action
					if (ImGui::MenuItem("Delete File")) {
						
						

						// Loop through all active entities
						for (std::size_t i = 0; i < componentFactory.getMaxEntity(); ++i) {
							if (!componentFactory.entityIsActive(i)) {
								continue;  // Ignore inactive entities
							}

							// Check if the entity has a texture component
							if (componentFactory.hasComponent<textureComponentType>(i)) {
								const textureComponentType& texComp = componentFactory.getComponentData<textureComponentType>(i);
								std::cout << "name: " << texComp.textureName << '\n';
								std::cout << "name item to delete: " << itemToDelete << '\n';
								// If this entity is using the texture we are deleting
								if (texComp.textureName == itemToDelete) {
									entitiesToUpdate.push_back(i);
									deletionTriggerTextureInUse = true;

								}	
							}

						}
						if (entitiesToUpdate.empty()) {
							deletionTrigger = true;              // Trigger the confirmation
						}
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
				// Open the confirmation popup if triggered
				if (deletionTriggerTextureInUse && !popupOpenedTextureInUse) {
					ImGui::OpenPopup("Confirm In Usage Texture Deletion");
					popupOpenedTextureInUse = true;
				}



			}
			if (deletionTrigger) {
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
				/*End Assets Explorer Here*/
			}
			else if (deletionTriggerTextureInUse) {
				// Confirm Deletion Popup
				if (ImGui::BeginPopupModal("Confirm In Usage Texture Deletion", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
					// Render the message only once per popup session
					std::string fileName = itemToDelete.substr(itemToDelete.find_last_of("\\") + 1);
					ImGui::Text("This texture is currently in use. Are you sure you want to delete: %s?", fileName.c_str());
					std::cout << "entities to update: " << entitiesToUpdate.size() << '\n';
					// "Yes" button deletes the file
					if (ImGui::Button("Yes")) {
						try {
							// Loop through entities that are using the texture and delete/remove them
							for (entityType entityId : entitiesToUpdate) {
								// Check if the entity has the texture component
								if (componentFactory.hasComponent<textureComponentType>(entityId)) {
									//change texture
									textureComponentType texture{};
									texture.textureName = "Tile_Cracked_Star_Fill";
									componentFactory.setComponent<textureComponentType>(entityId, texture);

								}
								
							}
							objectNames.clear();
							std::filesystem::remove(itemToDelete);
							std::cout << "Deleted file: " << fileName << std::endl;
							entitiesToUpdate.clear();
						}
						catch (const std::filesystem::filesystem_error& e) {
							std::cerr << "Error deleting file: " << e.what() << std::endl;
						}
						// Reset state after deletion
						deletionTriggerTextureInUse = false;
						popupOpenedTextureInUse = false;

						ImGui::CloseCurrentPopup();
					}

					ImGui::SameLine();

					// "No" button cancels the operation
					if (ImGui::Button("No")) {
						// Reset state after cancellation
						deletionTriggerTextureInUse = false;
						popupOpenedTextureInUse = false;

						ImGui::CloseCurrentPopup();
					}
				  ImGui::EndPopup();
				}
				
			}
			ImGui::End();
		}
		


		//Animation Controller
		animationControllerFn(false);

		//std::string objectName = "GameObject";
		// Load all texture assets for material
#endif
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

#ifdef ENABLE_EDITOR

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
#endif
		//Select fixed
		if (selectedBGMAudio != NO_ENTITY && selectedBGMAudio != audioBGMItemIndex) {
			audioBGMItemIndex = selectedBGMAudio;  // Update the selected item	
			audioSystemType::changeBGM(audioBGMKeys[selectedBGMAudio]);
		}
#ifdef ENABLE_EDITOR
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
#endif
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
#ifdef ENABLE_EDITOR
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
#endif
		if (selectedSFXAudio != NO_ENTITY) {
			auto audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedSFXAudio]);
			sfxVol = audioAsset.volume;
		}
		
		/*if (selectedBGMAudio != NO_ENTITY) {
			auto& audioAsset = assetsManager.getAsset<audioType>(audioKeys[selectedBGMAudio]);
			bgmVol = audioAsset.volume;
		}*/
#ifdef ENABLE_EDITOR
		gui::end();
		gui::begin("Assets");
		ImGui::SeparatorText("Spritesheet");
		static spriteSheetType selectedSpriteSheet{};

		//Select fixed
		if (ImGui::BeginCombo("Spritesheet", ( (spriteIndex>=0 && assetsManager.getAssetCount<spriteSheetType>() > 0) && selectedSprite < (spriteKeys.size()) )? (spriteKeys[selectedSprite]).c_str() : "Select Sprite")) {
			int ite = 0;
			for (std::unordered_map<std::string, spriteSheetType>::iterator i = spriteMap.begin(); i != spriteMap.end(); ++i, ite++) {
				//if ((i->second.type == ) {
				bool isSelected = (ite == spriteIndex);
				if (ImGui::Selectable((i->first).c_str(), isSelected)) {
					// Save the selected item
					selectedSprite = ite;
					selectedSpriteSheet = assetsManager.getAsset<spriteSheetType>(spriteKeys[selectedSprite]);

				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
			}
			ImGui::EndCombo();
		}
		if (spriteKeys.size() == 0) {
			for (std::unordered_map<std::string, spriteSheetType>::iterator i = spriteMap.begin(); i != spriteMap.end(); ++i) {
				spriteKeys.emplace_back(i->first);
			}
		}

		/*
		List of possible max numbers
		static char   s8_v = 127;
		static ImU8   u8_v = 255;
		static short  s16_v = 32767;
		static ImU16  u16_v = 65535;
		static ImS32  s32_v = -1;
		static ImU32  u32_v = (ImU32)-1;
		static ImS64  s64_v = -1;
		static ImU64  u64_v = (ImU64)-1;
		static float  f32_v = 0.123f;
		static double f64_v = 90000.01234567890123456789;
		How to change? Change this part
		ImGuiDataType_S8
		ImGuiDataType_U16
		*/

		static char stateRow{};
		stateRow = selectedSpriteSheet.rows;
		static char stateCol{}; 
		stateCol = selectedSpriteSheet.columns;
		static char stepBy = 1;
		ImGui::InputScalar("Rows", ImGuiDataType_S8, &selectedSpriteSheet.rows, true? &stepBy : NULL, NULL, "%d", ImGuiInputTextFlags_None);
		ImGui::InputScalar("Columns", ImGuiDataType_S8, &selectedSpriteSheet.columns, true? &stepBy : NULL, NULL, "%d", ImGuiInputTextFlags_None);
		if (ImGui::Button("Save")) {
			if ((selectedSprite < (spriteKeys.size()))){
				std::cout << "spritesheet name: " << spriteKeys[selectedSprite] << std::endl;
				std::cout << "Rows: " << selectedSpriteSheet.rows << std::endl;
				std::cout << "Columns: " << selectedSpriteSheet.columns << std::endl;
				std::cout << "Last modified time: " << selectedSpriteSheet.lastModifiedTime << std::endl;
				assetsManager.editAsset<spriteSheetType>(selectedSpriteSheet, spriteKeys[selectedSprite]);
				selectedSpriteSheet = assetsManager.getAsset<spriteSheetType>(spriteKeys[selectedSprite]);
			}
			


		}
		if (selectedSprite != NO_ENTITY) {
			if (selectedSprite != spriteIndex) {	
				spriteIndex = selectedSprite;  // Update the selected item	

			}
		}
		gui::end();

		
#endif
		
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
#ifdef ENABLE_EDITOR
		gui::begin("Inspector");


		ImGui::SeparatorText("Object");
		if (ImGui::Button("Add Game Object")) {
			//componentFactory.addEntity();
			commandManager.addCommand(std::make_unique<addObjectCommandType>(componentFactory));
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



		if (HUDSystem::selectedEntity != NO_ENTITY && componentFactory.entityIsActive(selectedEntity)) {
			if (componentFactory.hasComponent<xformComponentType>(HUDSystem::selectedEntity)) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(HUDSystem::selectedEntity);

				scale[0] = xformData.scale.x;
				scale[1] = xformData.scale.y;
				rot[0] = xformData.rotation;
				scaleFn();
				rotationFn();
			}
			if (componentFactory.hasComponent<positionComponentType>(HUDSystem::selectedEntity)) {
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(HUDSystem::selectedEntity);

				pos[0] = posData.pos.x;
				pos[1] = posData.pos.y;
				zComp = static_cast<float>(posData.layer);
				positionFn();
			}
			if (componentFactory.hasComponent<colorComponentType>(HUDSystem::selectedEntity)) {
				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(HUDSystem::selectedEntity);


				color[0] = colorData.r;
				color[1] = colorData.g;
				color[2] = colorData.b;
				color[3] = colorData.a;
				/// <summary>
				/// COLOR PICKER FOR BACKGROUND & OBJECTS (IF TEXTURE COLOR IS MODIFIABLE)
				/// </summary>
				colorFn();
			}
			if (componentFactory.hasComponent<textureComponentType>(HUDSystem::selectedEntity)) {
				textureComponentType texData = componentFactory.getComponentData<textureComponentType>(HUDSystem::selectedEntity);
				selectedTex = static_cast<int>(std::find(texKeys.begin(), texKeys.end(), texData.textureName) - texKeys.begin());
				texItemIndex++;
				textureFn();
			}
			if (componentFactory.hasComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity)) {
				boxCollider2DComponentType colliData = componentFactory.getComponentData<boxCollider2DComponentType>(HUDSystem::selectedEntity);
				checkBox = colliData.isGrid;
				gridFn();
			}
			//if (componentFactory.hasComponent<spriteSheetComponentType>(HUDSystem::selectedEntity)) {
			//	spriteSheetComponentType spriteSheetData = componentFactory.getComponentData<spriteSheetComponentType>(HUDSystem::selectedEntity);
			//	//spriteIndex++;

			//	ssRowsVar = spriteSheetData.rows;
			//	ssColumnsVar = spriteSheetData.columns;
			//	animationSpeedVar = spriteSheetData.animationSpeed;
			//	spritesheetFn();
			//}
			
			if (componentFactory.hasComponent<nameComponentType>(HUDSystem::selectedEntity)) {
				nameComponentType nameData = componentFactory.getComponentData<nameComponentType>(HUDSystem::selectedEntity);
				
				//std::string nameBox = nameData.name;
				//renameBuffer = nameData.name.c_str();
				strncpy_s(renameBuffer, nameData.name.c_str(), sizeof(renameBuffer));
				renameBuffer[sizeof(renameBuffer) - 1] = '\0';

				ImGui::SeparatorText("Change Object Name");
				// rename
				if (ImGui::InputText("##Rename", renameBuffer, sizeof(renameBuffer))) {
					if (selectedEntity != NO_ENTITY && objectNames.find(selectedEntity) != objectNames.end()) {
						objectNames[selectedEntity] = renameBuffer;

						// Update the component system
						nameComponentType nameComponent;
						nameComponent.name = std::string(renameBuffer);
						//componentFactory.setComponent<nameComponentType>(selectedEntity, nameComponent);
						commandManager.addCommand(std::make_unique<changeComponentDataCommandType<nameComponentType>>(componentFactory, HUDSystem::selectedEntity, nameData, nameComponent));
					}
				}
				//nameFn();
			}
			//@harriman, added this to show script only when script exists, else add component before script exists
			if (componentFactory.hasComponent<scriptComponentType>(HUDSystem::selectedEntity)) {
				scriptComponentType nameData = componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity);
				if (nameData.scriptName == "\x1") {
					nameData.scriptName = "png.none";
					componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, nameData);
				}
				curRefEntity= nameData.scriptName;
				std::vector<entityType> s = nameData.referencedEntity;
				scriptFn();
			}
			//@gabriel incomplete & wrong variable names, throws an error ? idk why
			if (componentFactory.hasComponent<textComponentType>(HUDSystem::selectedEntity)) {
				textComponentType textData = componentFactory.getComponentData<textComponentType>(HUDSystem::selectedEntity);
				//This part change to ur own variable, not a declaration of a string
				std::string textBox = textData.text;
				std::string textFile = textData.ttf;
				textFn();
			}
			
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

		if (ImGui::TreeNode("Edit Components"))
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
			std::vector <std::string> ExampleNames;
			for (std::map<componentIDType, std::string>::iterator i = components.begin(); i != components.end(); ++i) {
				if (i->second == "SpriteSheet") {
					continue;
				}
				ExampleNames.emplace_back(i->second);
			}
			static ImVector<int> items;
			static int items_next_id = 0;
			if (items_next_id == 0) { for (int n = 0; n < ExampleNames.size(); n++) { items.push_back(items_next_id++); } }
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
			
			ImGui::Text("Selected Items: %d/%d", selection.Size, items.Size);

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
							if (item_is_selected) {
								selectedComponents.emplace_back(ExampleNames[item_id % ExampleNames.size()]);
							}
							else {
								auto test = std::find(selectedComponents.begin(), selectedComponents.end(), ExampleNames[item_id % ExampleNames.size()]);
								if (test != selectedComponents.end())
								selectedComponents.erase(test);
							}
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
					int n = 0;
					for (std::map<componentIDType, std::string>::iterator i = components.begin(); i != components.end(); ++i) {

						if (n >= selectedComponents.size()) {
							break;
						}
						if (selectedComponents[n] == i->second) {

							addComponentFn(i->first);
							n++;
						}
					}

				}
				ImGui::SameLine();
				if (ImGui::Button("Delete")) {
					//std::set<ImGuiID>selected = selection._Storage();
					///// FIGURE OUTT HOW TO ADD THE SELECTED TO A SET OF DATA HERE AND MANIPULATE THE SCREEN
					///// CURRENTLY THINKING TO ADD A VECTOR, ADD TO THE VECTOR IN SELECTION AND THEN WHEN THIS IS PRESSED, ADD TO ANOTHER LIST. 
					///// SINCE EVERY ENTITY HAS A COMPONENT LIST, IT WILL BE QUITE EXPENSIVE.
					///// BUT SINCE IT GOES THROUGH LESS COMPUTATION FOR WHATEVER IT DOESNT NEED MAYBE IT WILL BE LESS. 
					///// WILL HAVE TO CHANGE THE WAY DATA IS RETRIEVED AND DISPLAYED (SAVE THINGS)
					int n = 0;
					for (std::map<componentIDType, std::string>::iterator i = components.begin(); i != components.end(); ++i) {

						if (n >= selectedComponents.size()) {
							break;
						}
						if (selectedComponents[n] == i->second) {
							delComponentFn(i->first);
							n++;
						}
					}
				}
				if (show_in_table)
				{
					ImGui::EndTable();
					if (widget_type == WidgetType_TreeNode)
						ImGui::PopStyleVar();
				}
				selectedComponents.clear();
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
		 
		
		
		/// <summary>
		/// SCALE, ROTATE & TRANSLATE SLIDERS OF TEXTURE/OBJECT
		/// </summary>
		//HUDSystem::scaleFn();
		
		//Removed (?)
		if (HUDSystem::selectedEntity == NO_ENTITY) { //Change the color for background only when nothing is selected
			if (currItemIndex == -2) {
				for (int i = 0; i < 3; i++) {
					bg[i] = color[i];
				}
			}

		}
		std::string objectName = "GameObject";
		

		//HUDSystem::scriptFn();


		ImGui::Checkbox("Render Background", &currentContext.getEditorContext().hasBackground);
		ImGui::Checkbox("Render Debug Drawing", &currentContext.getEditorContext().hasDebug);
		
		if (texCount >= assetsManager.getAssetCount<textureType>() - 1) texCount = 0;
		
		//if (spriteCount >= assetsManager.getAssetCount<spriteSheetType>() - 1) spriteCount = 0;

		//// Create the ImGui Combo dropdown list
		//if (HUDSystem::selectedEntity) {
		//	currItemIndex = static_cast<int>(HUDSystem::selectedEntity);
		//}
		//if (ImGui::BeginCombo("Object", (currItemIndex >= 0) && (entityCount) ? (objectName + std::to_string(HUDSystem::selectedEntity)).c_str() : currItemIndex == -2 ? "Background" : "Select Object")) {
		//	if (ImGui::Selectable("Background", true)) {
		//		currItemIndex = -2;
		//		HUDSystem::selectedEntity = NO_ENTITY;
		//		ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
		//		for (int i = 0; i < 3; i++) {
		//			color[i] = bg[i];
		//		}
		//	}
		//	else {
		//		for (int i = 0; i < entitiesArr.size(); i++) {
		//			bool isSelected = (currItemIndex == entitiesArr[i]);
		//			if (ImGui::Selectable((objectName + std::to_string(entitiesArr[i])).c_str(), isSelected)) {
		//				currItemIndex = static_cast<int>(entitiesArr[i]);  // Update the selected item
		//				HUDSystem::selectedEntity = entitiesArr[i];  // Save the selected item

		//			}
		//			if (isSelected) {
		//				ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
		//			}

		//			//itemSelected = true;
		//		}
		//	}


		//	ImGui::EndCombo();
		//}
		if (componentFactory.hasComponent<animatorComponentType>(HUDSystem::selectedEntity)) {

			animationFn();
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


#endif
		// FPS Enable/Disable
#ifdef ENABLE_EDITOR
		//componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);
		//glfwSetKeyCallback(window, key_callback);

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
		int currentFPS = static_cast<int>(currentContext.getFPSControl().getCurrentFPS());


		std::snprintf(globalFps, sizeof(globalFps), "%d", currentFPS);  // Format to 2 decimal places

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


#endif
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

		return true;
	}

	void HUDSystem::textFn() {

		ImGui::InputTextWithHint("Text", "Add text here", globalText, 256);

		// Ensure the initial font is loaded before displaying the UI
	
		if (ImGui::Combo("Font Type", &item_current, 
			[](void* data, int idx, const char** out_text) {
				auto& vec = *static_cast<std::vector<std::string>*>(data);
				if (idx < 0 || idx >= vec.size()) return false;
				*out_text = vec[idx].c_str();
				return true;
			},
			static_cast<void*>(&fontPaths), static_cast<int>(fontPaths.size()))) {
			if (item_current >= 0 && item_current < fontPaths.size()) {
				FontRenderer::ClearCache();  // Custom function to clear the previaous font texture
				std::string pathfile = "../Extern/Assets/Font/" + fontPaths[item_current] + ".ttf";
				if (!FontRenderer::ReloadFont(pathfile, fontSize, 27)) {
					std::cerr << "Failed to load font: " << fontPaths[item_current] << std::endl;
				}
			}
		}


		// CHANGING INTO SCRIPT
		static bool textColumnsChange = false;
		if (ImGui::Button("Create Text")) {
			//componentFactory.addEntity @SERENE HERE

			if (globalText != NULL && strcmp(globalText, "") != 0) {
				textComponentType textComponentExample;
				textComponentExample.text = globalText;
				textComponentExample.ttf = fontPaths[item_current];
				//positionComponentType texpos
				//componentFactory.setComponent<textComponentType>(componentIDType::kText);

				textColumnsChange = true;


				textureComponentType texture{};
				texture.textureName = "";
				componentFactory.setComponent<textureComponentType>(HUDSystem::selectedEntity
					, texture);

				componentFactory.setComponent<textComponentType>(HUDSystem::selectedEntity, textComponentExample);



				objectNames.clear();
			}
		}
	}

	void HUDSystem::rotationFn() {
		//Store old value for Cmd Manager
		xformComponentType oldData{};
		oldData.scale = Vector2DType{ scale[0], scale[1] };
		oldData.rotation = rot[0];


		if (ImGui::SliderFloat("Rotation", rot, -18.0, 18.0, "%.2f")) {
			if (HUDSystem::selectedEntity != NO_ENTITY) {
				xformComponentType xformData;
				xformData.rotation = rot[0];
				xformData.scale.x = scale[0];
				xformData.scale.y = scale[1];
				commandManager.addCommand(std::make_unique<changeComponentDataCommandType<xformComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, xformData));
			}
		}

	}
	void HUDSystem::positionFn() {
		//Store old value for Cmd Manager
		positionComponentType oldPos{};
		oldPos.pos = Vector2DType{ pos[0], pos[1] };
		oldPos.layer = static_cast<std::size_t>(zComp);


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
		//Cmd manager
		if ((posChanged || zChanged) && HUDSystem::selectedEntity != NO_ENTITY) {
			positionComponentType newPos{};
			newPos.pos = Vector2DType{ pos[0], pos[1] };
			newPos.layer = static_cast<std::size_t>(zComp);
			commandManager.addCommand(std::make_unique<changeComponentDataCommandType<positionComponentType>>(componentFactory, HUDSystem::selectedEntity, oldPos, newPos));
		}

		ImGui::PopItemWidth();
	}
	void HUDSystem::scaleFn() {
		//Store old value for Cmd Manager
		xformComponentType oldData{};
		oldData.scale = Vector2DType{ scale[0], scale[1] };
		oldData.rotation = rot[0];

		ImGui::SeparatorText("Scale");
		ImGui::PushItemWidth(150.f);
		bool scaleChanged = false;
		if (ImGui::InputFloat("###ScaleX", &scale[0], 0.5f, 0.5f, "%.2f")) {
			scaleChanged = true;
		}
		ImGui::SameLine();
		if (ImGui::InputFloat("##ScaleY", &scale[1], 0.5f, 0.5f, "%.2f" )) {
			scaleChanged = true;
		}
		ImGui::PopItemWidth();
		if (scaleChanged && HUDSystem::selectedEntity != NO_ENTITY) {
			xformComponentType xformData;
			xformData.scale.x = scale[0];
			xformData.scale.y = scale[1];
			xformData.rotation = rot[0];
			commandManager.addCommand(std::make_unique<changeComponentDataCommandType<xformComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, xformData));
		}

	}
	void HUDSystem::cameraFn(Camera& camera) {
		ImGui::SeparatorText("Set Camera Position");
		if (recalculate) {
			cachedCamInputWidth = ImGui::GetContentRegionAvail().x / 9.0f;
		}

		//ImGui::PushItemWidth(cachedCamInputWidth/ - 90.f); // Slightly reduce to account for spacing
		ImGui::PushItemWidth(110.f);
		ImGui::InputFloat("##X", &camera.getPosition().x, 10.0f, 10.0f, "%.0f");
		ImGui::SameLine();
		ImGui::InputFloat("##Y", &camera.getPosition().y, 10.0f, 10.0f, "%.0f");
		ImGui::SameLine();
		ImGui::InputFloat("##Z", &camera.getOrthographicSize(), 10.0f, 10.0f, "%.0f");
		ImGui::PopItemWidth(); // Reset width for subsequent widgets

		camera.setOrthographicSize(std::clamp(camera.getOrthographicSize(), 10.f, 3000.f));

	}
	void HUDSystem::textureFn() {
		if (!componentFactory.hasComponent<textureComponentType>(HUDSystem::selectedEntity)) {
			return;
		}
		ImGui::SeparatorText("Texture");

		// Load all texture assets for material
		texMap = assetsManager.getAllAssets<textureType>();
		if (texKeys.size() == 0) {
			for (std::unordered_map<std::string, textureType>::iterator i = texMap.begin(); i != texMap.end(); ++i) {
				texKeys.emplace_back(i->first);
				//texCount = 0;
			}
		}
		

		// Recalculate texItemIndex and selectedTex based on the current HUDSystem::selectedEntity
		auto& texComponent = componentFactory.getComponentData<textureComponentType>(HUDSystem::selectedEntity);
		if (HUDSystem::selectedEntity != NO_ENTITY) {
			if (componentFactory.hasComponent<textureComponentType>(HUDSystem::selectedEntity)) {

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
						//commandManager.addCommand(std::make_unique<changeComponentDataCommandType<textureComponentType>>(componentFactory, HUDSystem::selectedEntity, texComponent, texComponentData));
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
		//Store old value for Cmd Manager
		boxCollider2DComponentType oldData{};
		oldData.isGrid = checkBox;

		if (componentFactory.hasComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity)) {
			ImGui::SeparatorText("");

			ImGui::Checkbox("is Grid?", &checkBox);

			if (oldData.isGrid != checkBox && HUDSystem::selectedEntity != NO_ENTITY) {
				boxCollider2DComponentType xBoxData;
				xBoxData.isGrid = checkBox;
				commandManager.addCommand(std::make_unique<changeComponentDataCommandType<boxCollider2DComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, xBoxData));
			}
		}
	}
	void HUDSystem::colorFn() {
		//Store old value for Cmd Manager
		colorComponentType oldData{};
		oldData.r = color[0];
		oldData.g = color[1];
		oldData.b = color[2];
		oldData.a = color[3];


		ImGui::ColorPicker4("Color Picker", color);

		colorComponentType clr{};
		clr.r = color[0];
		clr.g = color[1];
		clr.b = color[2];
		clr.a = color[3];
		if (oldData != clr) {
			commandManager.addCommand(std::make_unique<changeComponentDataCommandType<colorComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, clr));
		}
		

	}
	void HUDSystem::scriptFn() {
		//Store old value for Cmd Manager
		scriptComponentType oldData = componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity);

		ImGui::SeparatorText("Script");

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
				//componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, std::move(newComponent));
				commandManager.addCommand(std::make_unique<changeComponentDataCommandType<scriptComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, newComponent));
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
					//componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, std::move(newComponent));
					commandManager.addCommand(std::make_unique<changeComponentDataCommandType<scriptComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, newComponent));
					curNewRefEntity = "";
					curNewRefEntityID = NO_ENTITY;
					currentContext.getEditorContext().reloadScript = true;
				}
			}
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
		if (HUDSystem::selectedEntity != NO_ENTITY && componentFactory.hasComponent<scriptComponentType>(HUDSystem::selectedEntity)) {

			const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& scriptClassMap = scriptEngineType::getInstance().getEntityClassesMap();
			//Selction for script
			if (ImGui::BeginCombo("Script", curScript.empty() ? "Select Script" : curScript.c_str())) {
				std::for_each(std::begin(scriptClassMap), std::end(scriptClassMap), [&](const std::pair<const std::string, std::unique_ptr<scriptClassType>>& scriptClass) {
					bool isSelected = !curScript.empty();
					if (ImGui::Selectable(scriptClass.first.c_str(), isSelected)) {
						curScript = scriptClass.first;
						if (HUDSystem::selectedEntity != NO_ENTITY) {
							currentContext.getEditorContext().reloadScript = true;
							scriptComponentType scriptComponent{};
							scriptComponent.scriptName = scriptClass.first;
							scriptComponent.referencedEntity = std::vector<entityType>();
							//componentFactory.setComponent<scriptComponentType>(HUDSystem::selectedEntity, scriptComponent);
							commandManager.addCommand(std::make_unique<changeComponentDataCommandType<scriptComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, scriptComponent));
						}
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
					}
					});
				ImGui::EndCombo();
			}
		}
	}
	void HUDSystem::animationControllerFn(bool controllerSwitch){
		static int selectedStateIndex = -1;
		static int selectedTransitionIndex = -1;
		/*Animation Controller Editor starts here*/
		if (componentFactory.hasComponent<animatorComponentType>(HUDSystem::selectedEntity)) {
			std::string controllerName = componentFactory.getComponentData<animatorComponentType>(HUDSystem::selectedEntity).controller;
			controllerAssetType& currController = assetsManager.getAsset<controllerAssetType>(curAnimationController.empty() ? controllerName : curAnimationController);
			static controllerAssetType selectedController = currController;
			if (selectedController.controllerName.empty() || selectedController.controllerName != currController.controllerName) {
				selectedController = currController;
			}
			ImVec2 ctrllerWindowSize = { 1000.f, 1000.f };
			ImGui::SetWindowSize(ctrllerWindowSize);
			// Create a window with two sections: a sidebar and the animation controller content
			ImGui::Begin("State Editor", nullptr, ImGuiWindowFlags_NoCollapse);

			// Split the window into two parts: sidebar and main content
			float sidebarWidth = 250.0f; // Width of the sidebar
			ImVec2 mainContentSize = ImVec2(ImGui::GetContentRegionAvail().x - sidebarWidth, ImGui::GetContentRegionAvail().y);

			// Sidebar
			ImGui::BeginChild("Sidebar", ImVec2(sidebarWidth, 0), true); // Create a sidebar child window

			ImGui::SeparatorText("Controller Settings");
			// Example text fields in the sidebar
			char controllerNameBuffer[256] = "";
			strncpy_s(controllerNameBuffer, selectedController.controllerName.c_str(), sizeof(controllerNameBuffer));
			if (ImGui::InputText("Name", controllerNameBuffer, IM_ARRAYSIZE(controllerNameBuffer))) {
				selectedController.controllerName = controllerNameBuffer;
			}

			char entryStateNameBuffer[256] = "";
			strncpy_s(entryStateNameBuffer, selectedController.entryState.c_str(), sizeof(entryStateNameBuffer));
			if (ImGui::InputText("Entry State", entryStateNameBuffer, IM_ARRAYSIZE(entryStateNameBuffer))) {
				selectedController.entryState = entryStateNameBuffer;
			}

			ImGui::Text("Settings");
			ImGui::Separator();
			static stateControllerType selectedState{};
			static std::string editedStateName{};
			if (controllerSwitch) {
				selectedState.name = ' ';
			}
			
			// Example dropdowns in the sidebar
			if (ImGui::BeginCombo("State Select", selectedStateIndex >= 0 ? selectedController.states[selectedStateIndex].name.c_str() : "Select State")) {

				for (size_t i = 0; i < selectedController.states.size(); i++) {
					bool isSelected = (i == selectedStateIndex);
					if (ImGui::Selectable(selectedController.states[i].name.c_str(), isSelected)) {
						selectedStateIndex = static_cast<int>(i); // Store the index
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();
					}
				}		

				ImGui::EndCombo();
			}

			if (selectedStateIndex >= 0) {
				auto& selectedState = selectedController.states[selectedStateIndex];
				ImGui::SeparatorText("State Settings");
					char stateNameBuffer[256] = "";
					strncpy_s(stateNameBuffer, selectedState.name.c_str(), sizeof(stateNameBuffer));
					if (ImGui::InputText("State Name", stateNameBuffer, IM_ARRAYSIZE(stateNameBuffer))) {
						selectedState.name = stateNameBuffer;
					}
					if (ImGui::BeginCombo("Clip Select", !selectedState.animationClip.empty() ? selectedState.animationClip.c_str() : "Select State")) {
						static int selectedClipIndex = -1;
						int i = 0;
						// Display all existing clips
						for (const auto& pair : clipAssets) {
							bool isSelected = (pair.first == selectedState.animationClip);
							if (ImGui::Selectable(pair.first.c_str(), isSelected)) {
								selectedClipIndex = static_cast<int>(i); // Store the index
								selectedState.animationClip = pair.first; // Set the selected clip
							}
							if (isSelected) {
								ImGui::SetItemDefaultFocus();
							}
							i++;
						}

						// Add the "Add New State" option as the last item
						if (ImGui::Selectable("Add New Clip")) {
							animationClipAssetType newClip{};
							newClip.stateName = selectedState.name;
							std::string clipFileName = "newClip" + std::to_string(clipAssets.size()); // Placeholder; replace with input logic
							clipAssets[clipFileName] = newClip;
							selectedClipIndex = static_cast<int>(clipAssets.size()) - 1;
							selectedState.animationClip = clipFileName; // Set the newly added clip as selected

						}

						ImGui::EndCombo();
					}


					const char* loopOptions[] = { "None", "Loop", "Reverse Loop" };
					if (ImGui::BeginCombo("Loop Type", loopOptions[selectedState.loop])) {
						for (int i = 0; i < IM_ARRAYSIZE(loopOptions); ++i) {
							bool isSelected = (selectedState.loop == i);
							if (ImGui::Selectable(loopOptions[i], isSelected)) {
								selectedState.loop = i;  // Update selected state when an option is chosen
							}
							if (isSelected) {
								ImGui::SetItemDefaultFocus(); // Set default focus on the currently selected item
							}
						}
						ImGui::EndCombo();
					}
					//ImGui::Checkbox("Loop", &selectedState.loop);

				ImGui::SeparatorText("Transitions");
					if (ImGui::Button("+"))
					{
						transitionControllerType newTransition;
						newTransition.toState = "";
						newTransition.exitTime = 0.0f;
						newTransition.transitionDuration = 0.0f;
						selectedState.transitions.push_back(newTransition);
					}
					ImGui::SameLine(); // Make sure the buttons appear side by side
					if (ImGui::Button("-"))
					{
					}
					// Example dropdowns in the sidebar
					//if (ImGui::BeginCombo("Transition Select", selectedTransitionIndex >= 0 ? selectedController.states[selectedStateIndex].transitions[selectedTransitionIndex].toState.c_str() : "Select Transition")) {

					//	for (size_t i = 0; i < selectedController.states[selectedStateIndex].transitions.size(); i++) {
					//		bool isSelected = (i == selectedTransitionIndex);
					//		if (ImGui::Selectable(selectedController.states[selectedStateIndex].transitions[i].toState.c_str(), isSelected)) {
					//			selectedTransitionIndex = static_cast<int>(i); // Store the index
					//		}
					//		if (isSelected) {
					//			ImGui::SetItemDefaultFocus();
					//		}
					//	}

					//	ImGui::EndCombo();
					//}
					//if (selectedTransitionIndex >= 0) {
					//	auto& selectedTransition = selectedController.states[selectedStateIndex].transitions[selectedTransitionIndex];
					//	ImGui::InputFloat("##Exit Time", &selectedTransition.exitTime, 0.1f, 0.1f, "%.1f");
					//	ImGui::SameLine();
					//	ImGui::Text("Exit Time");

					//	ImGui::InputFloat("##Transition Time", &selectedTransition.transitionDuration, 0.1f, 0.1f, "%.1f");
					//	ImGui::SameLine();
					//	ImGui::Text("Transition Time");
					//	ImGui::Spacing();

					//	ImGui::Text("Conditions");
					//	ImGui::Separator();
					//	for (auto& condition : selectedTransition.conditions) {
					//		char parameterConditionBuffer[256] = "";
					//		strncpy_s(parameterConditionBuffer, condition.parameter.c_str(), sizeof(parameterConditionBuffer));
					//		if (ImGui::InputText("Condition Name", parameterConditionBuffer, IM_ARRAYSIZE(parameterConditionBuffer))) {
					//			condition.parameter = parameterConditionBuffer;
					//		}


					//	}
					//}
					for (auto& transition : selectedState.transitions) {
						if (ImGui::BeginCombo("To Move To", !transition.toState.empty() ? transition.toState.c_str() : "Select Transition")) {
							static int selectedTransitionIndex2 = -1;

							// Loop through all states to allow transition selection
							for (size_t i = 0; i < selectedController.states.size(); i++) {
								bool isSelected = (transition.toState == selectedController.states[i].name); // Check if the transition is pointing to this state

								if (ImGui::Selectable(selectedController.states[i].name.c_str(), isSelected)) {
									// When selected, update the transition's toState to the selected state
									transition.toState = selectedController.states[i].name;
									selectedTransitionIndex2 = static_cast<int>(i); // Update the index to reflect the selected state
								}

								// Set focus on the selected item
								if (isSelected) {
									ImGui::SetItemDefaultFocus();
								}
							}

							ImGui::EndCombo();
						}
						ImGui::InputFloat("##Exit Time",&transition.exitTime, 0.1f, 0.1f, "%.1f");
						ImGui::SameLine();
						ImGui::Text("Exit Time");

						ImGui::InputFloat("##Transition Time", &transition.transitionDuration, 0.1f, 0.1f, "%.1f");
						ImGui::SameLine();
						ImGui::Text("Transition Time");
						ImGui::Spacing();

						ImGui::Text("Conditions");
						ImGui::Separator();
						for (auto& condition : transition.conditions) {
							char parameterConditionBuffer[256] = "";
							strncpy_s(parameterConditionBuffer, condition.parameter.c_str(), sizeof(parameterConditionBuffer));
							if (ImGui::InputText("Condition Name", parameterConditionBuffer, IM_ARRAYSIZE(parameterConditionBuffer))) {
								condition.parameter = parameterConditionBuffer;
							}
						

						}
					}
				ImGui::SeparatorText("Conditions");

				//if (ImGui::Button("Save")) {
				//	if (selectedStateIndex >= 0 && !selectedState.name.empty()) {
				//		assetsManager.editAsset<controllerAssetType>(selectedController, controllerName);
				//	}
				//}
			}

			// You can add more dropdowns, checkboxes, or text fields as needed
			ImGui::EndChild();  // End the sidebar

			// Main content area (Animation Controller area)
			ImGui::SameLine();  // Align the main content beside the sidebar
			ImGui::BeginChild("Animation Controller Area", mainContentSize, true);

			ImVec2 ctrllerWindowTestSize = { 800.f, 500.f };
			ImGui::SetWindowSize(ctrllerWindowTestSize);
			ImGui::Begin("Animation Controller", nullptr, ImGuiWindowFlags_NoMove);
			DrawGraphBackground();
			ImVec2 windowPos = ImGui::GetWindowPos();
			ImVec2 mousePos = ImGui::GetMousePos();
			ImVec2 basePos = { ImGui::GetWindowSize()};
			ImVec2 UnclashStatePos = {};
			
			/*std::cout << "X WinPos:" << windowPos.x << std::endl;
			std::cout << "Y WinPos:" << windowPos.y << std::endl;
			std::cout << std::endl;
			std::cout << "X size:" << basePos.x << std::endl;
			std::cout << "Y size:" << basePos.y << std::endl;
			std::cout  << std::endl;*/

			ImVec2 boxSize = { basePos.x / 5.f, basePos.y / 10.f };
			// Draw arrows between the states
			for (size_t i = 0; i < selectedController.states.size(); i++) {
				//ImVec2 startPos = { 50 + static_cast<float>(i) * 100 + windowPos.x, 50 + windowPos.y + static_cast<float>(i) * 100 + 50 };
				//ImVec2 endPos = { 50 + static_cast<float>(i + 1) * 100 + windowPos.x, 50 + windowPos.y + static_cast<float>(i + 1) * 100 + 50 };
				auto& state = selectedController.states[i];
				//auto& state = selectedController.states[i];
				UnclashStatePos = { selectedController.states[i].position.x, selectedController.states[i].position.x };
				for (size_t j = 0; j < selectedController.states.size() ; j++) {
					auto& state2 = selectedController.states[j];
					if (state.transitions.size() == 0) {
						continue;
					}
 					if (state2.name == state.transitions[0].toState) {
						//auto& state2 = selectedController.states[i+1];
						ImVec2 startPos = { windowPos.x + state.position.x,windowPos.y + state.position.y };
						ImVec2 endPos = { windowPos.x + state2.position.x,windowPos.y + state2.position.y };

						//// Calculate the midpoint between the two states
						/*ImVec2 midStart = { windowPos.x + basePos.x / 2.0f + state.position.x + 60 ,windowPos.y + basePos.y / 2.0f + state.position.y + 20 };
						ImVec2 midEnd = { windowPos.x + basePos.x / 2.0f + state.position.x +60 ,windowPos.y + basePos.y / 2.0f + state.position.y +20};*/

						ImVec2 midStart = ImVec2(startPos.x + boxSize.x / 2.f, startPos.y + boxSize.y / 2.f);  // Center of the starting state
						ImVec2 midEnd = ImVec2(endPos.x + boxSize.x / 2.f, endPos.y + boxSize.y / 2.f);      // Center of the ending state
						ImVec2 midHalf = ImVec2((midStart.x + midEnd.x) / 2.f, (midStart.y + midEnd.y) / 2.f);      // Center of the ending state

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
						ImVec2 arrowLeft = ImVec2(midHalf.x - direction.x * arrowSize + perpendicular.x * 5, midHalf.y - direction.y * arrowSize + perpendicular.y * 5);
						ImVec2 arrowRight = ImVec2(midHalf.x - direction.x * arrowSize - perpendicular.x * 5, midHalf.y - direction.y * arrowSize - perpendicular.y * 5);

						// Draw the arrowhead (filled triangle)
						ImGui::GetWindowDrawList()->AddTriangleFilled(midHalf, arrowLeft, arrowRight, IM_COL32(255, 255, 255, 255));
					}
				}
				
			}

			bool stateDrag = false;
			// Loop through the states to display them
			for (size_t i = 0; i < selectedController.states.size(); i++) {
				auto& state = selectedController.states[i];
				if (state.position.x == UnclashStatePos.x && state.position.y == UnclashStatePos.y) {
					state.position.x += boxSize.x;
					state.position.x += boxSize.y;
					
					if (state.position.x >= basePos.x && state.position.y >= basePos.y) {
						state.position.x -= boxSize.x * 2;
						state.position.y -= boxSize.y * 2;
					}
				}

				//ImVec2 statePos = { 50 + static_cast<float>(i) * 100 + windowPos.x, 50 + windowPos.y + static_cast<float>(i) * 100 + 50 };
				ImVec2 statePos = { windowPos.x + state.position.x, windowPos.y + state.position.y };
				// Draw the rectangle for the state
				ImVec2 statePos2{ statePos.x + boxSize.x, statePos.y + boxSize.y };
				if (selectedController.states[i].name == selectedController.entryState)
					ImGui::GetWindowDrawList()->AddRectFilled(statePos, statePos2, IM_COL32(0, 255, 0, 255));
				else
					ImGui::GetWindowDrawList()->AddRectFilled(statePos, statePos2, IM_COL32(128, 128, 128, 255));

				// Draw the name of the state inside the rectangle
				ImVec2 textPos = { (statePos2.x - statePos.x) / 3.f + statePos.x, (statePos2.y - statePos.y) / 3.f + statePos.y };
				ImGui::GetWindowDrawList()->AddText({ textPos.x, textPos.y }, IM_COL32(0, 0, 0, 255), state.name.c_str());

				if (ImGui::IsMouseClicked(0) && ImGui::IsMouseHoveringRect(statePos, statePos2)) {
					selectedState = state;
					selectedStateIndex = i;
					// This state was clicked, open the animation clip editor window for this state
					clipEditorOpen = true;
				}
				if (ImGui::IsMouseDown(0) && ImGui::IsMouseDragging(0) && ImGui::IsMouseHoveringRect(statePos, statePos2) && !stateDrag){
					stateDrag = true;
					std::cout << "STATE POS X" << state.position.x <<std::endl;
					std::cout << "STATE POS Y" << state.position.y << std::endl;
					
					std::cout << "DATA POS X" << statePos.x << std::endl;
					std::cout << "DATA POS Y" << statePos.y << std::endl;
					/*ImVec2 mousePos2 = ImGui::GetMousePos();
					mousePos2.x -= windowPos.x;
					mousePos2.y -= windowPos.y;*/
					ImVec2 mousePos2 = ImGui::GetMouseDragDelta(0);
					std::cout << "MOUSE POS X" << mousePos2.x << std::endl;
					std::cout << "MOUSE POS Y" << mousePos2.y << std::endl;
					
					//if ((mousePos2.x - windowPos.x >= 0 && mousePos2.x - windowPos.x <= basePos.x) || ((mousePos2.y - windowPos.y) >= 0 && (mousePos2.y - windowPos.y) <= basePos.y)) {
					/*state.position.x = (mousePos2.x - windowPos.x);
					state.position.y = (mousePos2.y - windowPos.y);*/

					//}
					if (mousePos2.x != 6 || mousePos2.y != -1) {

						state.position.x = mousePos2.x;
						state.position.y = mousePos2.y;
					}
					//transitionControllerType trans = state.transitions[0];
					
					//assetsManager.editAsset<controllerAssetType>(selectedController, controllerName);
					
					std::cout << "STATE POS X" << state.position.x;
					std::cout << "STATE POS Y" << state.position.y;
					
				}

			}
			if (ImGui::Button("Save")) {
				const std::string animationPath = "../Extern/Assets/Animation"; // Placeholder; replace with input logic
				std::string controllerPath = animationPath + "/" + selectedController.controllerName + ".json";
				std::string clipPath = animationPath + "/Clips";
				for (auto& clip : clipAssets) {
					if (!fileManagerType::getInstance().fileExists(clipPath + "/" + clip.first + ".json")){
						fileManagerType::getInstance().createEmptyFile(clipPath + "/" + clip.first + ".json");
					}
					assetsManager.editAsset<animationClipAssetType>(clip.second, clip.first);

				}
				assetsManager.editAsset<controllerAssetType>(selectedController, controllerName);


			}
			if (ImGui::Button("Add State")) {
				/*struct conditionsControllerType {
					std::string parameter;
					std::string comparison;
					std::string value;
				};
				struct transitionControllerType {
					std::string toState;
					std::vector<conditionsControllerType> conditions;
					float exitTime;
					float transitionDuration;
				};
				struct stateControllerType {
					std::string name;
					std::string animationClip;
					bool loop;
					std::vector<transitionControllerType> transitions;
					Vector2DType position;
				};*/

				stateControllerType stateCon{};
				std::random_device rd;  // Obtain a random seed from the system
				std::mt19937 gen(rd()); // Mersenne Twister random number generator
				std::uniform_int_distribution<> disX(0, 500);
				float randX = static_cast<float>(disX(gen));
				std::uniform_int_distribution<> disY(0, 250);
				float randY = static_cast<float>(disY(gen));
				stateCon.name = "State" + std::to_string(selectedController.states.size());
				stateCon.animationClip = "Clip" + std::to_string(selectedController.states.size());
				stateCon.loop = false;
				stateCon.position = { randX, randY};
				std::cout << "RAND X" << randX << "RAND Y" << randY << std::endl;
				selectedController.states.push_back(stateCon);

			}

			ImGui::End(); // End the animation controller area

			ImGui::EndChild(); // End the main content area

			ImGui::End(); // End the main window

			if (clipEditorOpen) {
				openAnimationClipEditor(selectedState);
			}
			
		}



	}
	void HUDSystem::animationFn() {
		//Store old value for Cmd Manager
		animatorComponentType oldData = componentFactory.getComponentData<animatorComponentType>(HUDSystem::selectedEntity);

		ImGui::SeparatorText("Animator");
		//@felix i moved this line here from the top of the prev function, hope it dont break anything
		//Selction for animation controller
		if (ImGui::BeginCombo("Controller", curAnimationController.empty() ? "Select Controller" : curAnimationController.c_str())) {
			std::for_each(std::begin(controllerClassMap), std::end(controllerClassMap), [&](const std::pair<const std::string, controllerAssetType>& controllerClass) {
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
						//componentFactory.setComponent<animatorComponentType>(HUDSystem::selectedEntity, animatorComponent);
						commandManager.addCommand(std::make_unique<changeComponentDataCommandType<animatorComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, animatorComponent));
					}
					animationControllerFn(true);
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();  // Ensure the selected item is focused
				}
				});
			ImGui::EndCombo();
		}

		//componentFactory.setComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity, xBoxData);
		
	}

	void HUDSystem::spritesheetFn() {
		//Store old value for Cmd Manager
		//spriteSheetComponentType oldData = componentFactory.getComponentData<spriteSheetComponentType>(HUDSystem::selectedEntity);
		//oldData.animationSpeed = animationSpeedVar;
		//oldData.columns = ssColumnsVar;
		//oldData.rows = ssRowsVar;
		//
		//ImGui::SeparatorText("SpriteSheet");
		//// InputFloat fields for position
		////bool ssRowsChanged = false;
		////bool ssColumnsChanged = false;
		////bool ssAnimationSpeed = false;
		//if (ImGui::InputScalar("##SSrows", ImGuiDataType_U64, &ssRowsVar)) {
		//	//ssRowsChanged = true;
		//}
		//if (ImGui::InputScalar("##SScolumns", ImGuiDataType_U64, &ssColumnsVar)) {
		//	//ssColumnsChanged = true;
		//}
		//if (ImGui::InputFloat("##SSanimationSpeed", &animationSpeedVar, 0.5f, 0.5f, "%.1f")) {
		//	//ssAnimationSpeed = true;
		//}

		//spriteSheetComponentType spriteSheetData;
		//spriteSheetData.rows = ssRowsVar;
		//spriteSheetData.columns = ssColumnsVar;
		//spriteSheetData.animationSpeed = animationSpeedVar;
		//if (oldData != spriteSheetData && HUDSystem::selectedEntity != NO_ENTITY) {
		//	commandManager.addCommand(std::make_unique<changeComponentDataCommandType<spriteSheetComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData, spriteSheetData));
		//}

		////if (ssRowsChanged && HUDSystem::selectedEntity != NO_ENTITY) {
		////	spriteSheetComponentType spriteSheetData;
		////	spriteSheetData.rows = ssRowsVar;
		////	spriteSheetData.columns = ssColumnsVar;
		////	spriteSheetData.animationSpeed = animationSpeedVar;
		////	componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		////}

		////if (ssColumnsChanged && HUDSystem::selectedEntity != NO_ENTITY) {
		////	spriteSheetComponentType spriteSheetData;
		////	spriteSheetData.rows = ssRowsVar;
		////	spriteSheetData.columns = ssColumnsVar;
		////	spriteSheetData.animationSpeed = animationSpeedVar;
		////	componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		////}
		////if (ssAnimationSpeed && HUDSystem::selectedEntity != NO_ENTITY) {
		////	spriteSheetComponentType spriteSheetData;
		////	spriteSheetData.rows = ssRowsVar;
		////	spriteSheetData.columns = ssColumnsVar;
		////	spriteSheetData.animationSpeed = animationSpeedVar;
		////	componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		////}

	}

	//To Serene: could have use template maybe T_T
	void HUDSystem::delComponentFn(componentIDType id) {
		if (selectedEntity == NO_ENTITY) {
			return;
		}
		switch (id) {
		case png::componentIDType::kNone: {
			break;
		}
		case png::componentIDType::kColor: {
			if (componentFactory.hasComponent<colorComponentType>(HUDSystem::selectedEntity)){
				colorComponentType oldData = componentFactory.getComponentData<colorComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<colorComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kPosition: {
			if (componentFactory.hasComponent<positionComponentType>(HUDSystem::selectedEntity)) {
				positionComponentType oldData = componentFactory.getComponentData<positionComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<positionComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kXForm: {
			if (componentFactory.hasComponent<xformComponentType>(HUDSystem::selectedEntity)) {
				xformComponentType oldData = componentFactory.getComponentData<xformComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<xformComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kVelocity: {
			if (componentFactory.hasComponent<velocityComponentType>(HUDSystem::selectedEntity)) {
				velocityComponentType oldData = componentFactory.getComponentData<velocityComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<velocityComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kXFormMatrix: {
			if (componentFactory.hasComponent<xformMatrixComponentType>(HUDSystem::selectedEntity)) {
				xformMatrixComponentType oldData = componentFactory.getComponentData<xformMatrixComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<xformMatrixComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kTexture: {
			if (componentFactory.hasComponent<textureComponentType>(HUDSystem::selectedEntity)) {
				textureComponentType oldData = componentFactory.getComponentData<textureComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<textureComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));

			}
			break;
		}
		case png::componentIDType::kSpriteSheet: {
			if (componentFactory.hasComponent<spriteSheetComponentType>(HUDSystem::selectedEntity)) {
				spriteSheetComponentType oldData = componentFactory.getComponentData<spriteSheetComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<spriteSheetComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kBoxCollider2D: {
			if (componentFactory.hasComponent<boxCollider2DComponentType>(HUDSystem::selectedEntity)) {
				boxCollider2DComponentType oldData = componentFactory.getComponentData<boxCollider2DComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<boxCollider2DComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kScript: {
			if (componentFactory.hasComponent<scriptComponentType>(HUDSystem::selectedEntity)) {
				scriptComponentType oldData = componentFactory.getComponentData<scriptComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<scriptComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kName: {
			if (componentFactory.hasComponent<nameComponentType>(HUDSystem::selectedEntity)) {
				nameComponentType oldData = componentFactory.getComponentData<nameComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<nameComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kAnimator: {
			///TO CHECK W FELIX WHAT COMPONENTS ARE REQUIRED FOR A ANIMATOR
			if (componentFactory.hasComponent<animatorComponentType>(HUDSystem::selectedEntity)) {
				animatorComponentType oldData = componentFactory.getComponentData<animatorComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<animatorComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		case png::componentIDType::kText: {
			if (componentFactory.hasComponent<textComponentType>(HUDSystem::selectedEntity)) {
				textComponentType oldData = componentFactory.getComponentData<textComponentType>(HUDSystem::selectedEntity);
				commandManager.addCommand(std::make_unique<deleteComponentCommandType<textComponentType>>(componentFactory, HUDSystem::selectedEntity, oldData));
			}
			break;
		}
		default: {
			throw "Unknown Case of Component Selected";
		}

		}
		/*if (ssAnimationSpeed && HUDSystem::selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		}*/

	}
	void HUDSystem::addComponentFn(componentIDType id){
		if (selectedEntity == NO_ENTITY) {
			return;
		}
		switch (id) {
		case png::componentIDType::kNone: {
			break;
			}
		case png::componentIDType::kColor: {
			if (componentFactory.hasComponent<colorComponentType>(selectedEntity)) {
				return;
			}
			/*colorComponentType comp;
			comp.a = 255;
			comp.r = 255;
			comp.g = 255;
			comp.b = 255;
			componentFactory.setComponent<colorComponentType>(selectedEntity, comp);*/
			commandManager.addCommand(std::make_unique<addComponentCommandType<colorComponentType>>(componentFactory, HUDSystem::selectedEntity));
			break;
		}
		case png::componentIDType::kPosition: {
			if (componentFactory.hasComponent<positionComponentType>(selectedEntity)) {
				return;
			}
			positionComponentType comp;
			comp.pos = { 10, 10 };
			comp.layer = 1;
			componentFactory.setComponent<positionComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kXForm: {
			if (componentFactory.hasComponent<xformComponentType>(selectedEntity)) {
				return;
			}
			xformComponentType comp;
			comp.rotation = 255;
			comp.scale = { 10, 10 };
			componentFactory.setComponent<xformComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kVelocity: {
			if (componentFactory.hasComponent<velocityComponentType>(selectedEntity)) {
				return;
			}
			velocityComponentType comp;
			comp.velocity = { 10, 10 };
			componentFactory.setComponent<velocityComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kXFormMatrix: {
			if (componentFactory.hasComponent<xformMatrixComponentType>(selectedEntity)) {
				return;
			}
			xformMatrixComponentType comp;
			comp.xformMatrix = { 0, 0 , 0, 0, 0, 0 , 0, 0, 0, 0 , 0, 0, 0, 0 , 0, 0 };
			componentFactory.setComponent<xformMatrixComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kTexture: {
			if (componentFactory.hasComponent<textureComponentType>(selectedEntity)) {
				return;
			}
			textureComponentType comp;
			comp.textureName = "Tile_Cracked_Star_Fill";
			componentFactory.setComponent<textureComponentType>(selectedEntity, comp);
			break;
		}
		//case png::componentIDType::kSpriteSheet: {
		//	if (componentFactory.hasComponent<spriteSheetComponentType>(selectedEntity)) {
		//		return;
		//	}
		//	spriteSheetComponentType comp;
		//	comp.animationSpeed = 0;
		//	comp.columns = 1;
		//	comp.rows = 1;
		//	componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, comp);
		//	break;
		//}
		case png::componentIDType::kBoxCollider2D: {
			if (componentFactory.hasComponent<boxCollider2DComponentType>(selectedEntity)) {
				return;
			}
			boxCollider2DComponentType comp;
			comp.height = 10;
			comp.isGrid = true;
			comp.width = 10;
			componentFactory.setComponent<boxCollider2DComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kScript: {
			if (componentFactory.hasComponent<scriptComponentType>(selectedEntity)) {
				return;
			}
			scriptComponentType comp;
			comp.referencedEntity = {};
			comp.scriptName = true;
			componentFactory.setComponent<scriptComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kName: {
			if (componentFactory.hasComponent<nameComponentType>(selectedEntity)) {
				return;
			}
			nameComponentType comp;
			std::string s = "New Object " + std::to_string(selectedEntity);
			comp.name = s;
			componentFactory.setComponent<nameComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kAnimator: { 
			if (componentFactory.hasComponent<animatorComponentType>(selectedEntity)) {
				if (componentFactory.hasComponent<spriteSheetComponentType>(selectedEntity)) {
					return;
				}
				spriteSheetComponentType ssComp;
				ssComp.spriteSheetName = "";
				ssComp.spriteSheetID = 0;
				componentFactory.setComponent<spriteSheetComponentType>(selectedEntity, ssComp);
			}
			animatorComponentType comp;;
			comp.controller = "testController";
			componentFactory.setComponent<animatorComponentType>(selectedEntity, comp);
			break;
		}
		case png::componentIDType::kText: {
			if (componentFactory.hasComponent<textComponentType>(selectedEntity)) {
				return;
			}
			textComponentType comp;
			comp.text = "";
			comp.ttf = ""; // insert default tff here
			componentFactory.setComponent<textComponentType>(selectedEntity, comp);
			break;
		}
		default: {
			throw "Unknown Case of Component Selected";
		}

		}
		/*if (ssAnimationSpeed && HUDSystem::selectedEntity != NO_ENTITY) {
			spriteSheetComponentType spriteSheetData;
			spriteSheetData.rows = ssRowsVar;
			spriteSheetData.columns = ssColumnsVar;
			spriteSheetData.animationSpeed = animationSpeedVar;
			componentFactory.setComponent<spriteSheetComponentType>(HUDSystem::selectedEntity, spriteSheetData);
		}*/

	}


}