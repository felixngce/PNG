#pragma once

/* Start Header
*****************************************************************/
/*!
\file   HUDSystem.h
\author Soo En Serene, s.enserene, 2301500
\par    s.enserene@digipen.edu
\date   Sept 21, 2024
\brief  This declares functions for HUD system.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "factory.h"
#include <string>
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>
#include "SystemManager.h"
#include "Assets.h"
#include "Events.h"
#include "Camera.h"
#include "CurrentContext.h"
#include "CommandManager.h"

namespace png
{
	extern char globalText[256];
	extern float globalTextSizeX;
	extern float globalTextSizeY;
	extern float globalRed;
	extern float globalGreen;
	extern float globalBlue;
	extern float globalAlpha;
	extern float globalX;
	extern float globalY;
	extern bool globalEnable;
	extern char globalFps[16];

	class fileManagerType;
	class commandManagerType;
	class HUDSystem {
	public:
		HUDSystem(factoryType& cF, assetsManagerType& ass, sceneManagerType& scene, systemManagerType& sys, eventManagerType& event) : componentFactory{ cF }, sceneManager{ scene }, assetsManager{ ass }, systemManager{ sys }, eventManager{ event }, commandManager{ cF } {
		

		}
		int countFilesInPath(const std::filesystem::path& directoryPath);
		static void focusCallBack(GLFWwindow* window, int focused);
		
		void initialize(GLFWwindow* window);
		bool Update(GLFWwindow* , Camera&);
		//void RenderUI(audioComponentType& audio);

		//TODO: Put in imgui layer
		static entityType getSelectedEntity() { return selectedEntity; }
		static void setSelectedEntity(entityType entity) { selectedEntity = entity; }

		//static glm::mat4 viewMatrix() {
		//	return camera.getViewMatrix();
		//}
		//static glm::mat4 projectionMatrix() {
		//	return camera.getProjectionMatrix();
		//}
		//static void screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight) {
		//	camera.screenToWorldCoords(x, y, screenWidth, screenHeight);
		//}
		//static void setCameraPosition(float x, float y) {
		//	camera.setPosition(x, y);
		//}
		//static void getCameraPosition(float& x, float& y) {
		//	glm::vec3 pos = camera.getPosition();
		//	x = pos.x;
		//	y = pos.y;
		//}

		//static float getOrthographicSize() {
		//	return camera.getOrthographicSize();
		//}

		//static void setOrthographicSize(float size) {
		//	camera.setOrthographicSize(size);
		//}
		////////
		//static Camera camera;
		static entityType selectedEntity;

		static float getRotation() {
			return rot[0];
		}

		static void setRotation(float value) {
			rot[0] = value;
		}

		static float getScaleX() {
			return scale[0];
		}

		static float getScaleY() {
			return scale[1];
		}

		static void setScale(float x, float y) {
			scale[0] = x;
			scale[1] = y;
		}

		//Drawing ImGui Functions
		void rotationFn();
		void positionFn();
		void scaleFn();
		void cameraFn(Camera& camera);
		void textureFn();
		void gridFn();
		void scriptFn();
		void animationFn();
		void animationControllerFn(bool);
		void spritesheetFn();
		void colorFn();
		void textFn();
		void spriteSheetAssetFn();
		void delComponentFn(componentIDType id);
		void addComponentFn(componentIDType id);
		void openAnimationClipEditor(const stateControllerType& selectedState);
	private:
		
		//Map of Functions

		static std::unordered_map < std::string, png::textureType, std::hash<std::string>, std::equal_to < std::string>, std::allocator<std::pair<std::string const, textureType>>> texMap;
		//ALL STATIC DATA
		static float timelineStart ;
		static float timelineEnd;
		static size_t initialAudioCount;
		static size_t initialTextureCount;
		static size_t initialSpriteCount;
		static size_t initialFontCount;
		static std::string curRefEntity;
		static entityType curRefEntityID;
		static std::string curNewRefEntity;
		static entityType curNewRefEntityID;

		static float cachedCamInputWidth; // Cache for input width
		static bool recalculate;       // Trigger recalculation
		static float sfxVol;
		static float masterSFXVol;
		static float masterBGMVol;
		//const std::vector<prefabInfoType> prefabArrayRf = componentFactory.factoryType::getPrefabArray();
		//static std::vector<std::size_t> prefabArr;
		static int selectedPrefab;
		static int prefabCount;

		static int entityCount;
		static entityType currItemIndex;
		static int texItemIndex;
		static std::string curScript;
		static int audioBGMItemIndex;
		static int audioSFXItemIndex;
		static int spriteIndex;
		/*End Assets Explorer Here*/
		
		static std::map<componentIDType, std::string> components;
		static std::string curAnimationController;
		static std::vector<std::string> selectedComponents;
		
		static std::vector<std::string> texKeys;
		static std::vector<std::string> spriteKeys;
		static std::vector<std::string> fontPaths;
		static std::vector<std::string> audioKeys;
		static std::vector<std::string> audioBGMKeys;
		static int texCount;
		static int spriteCount;
		static int audioSFXCount;
		static int audioBGMCount;
		static int selectedTex;
		static int selectedSprite;
		static int selectedSFXAudio;
		static int selectedBGMAudio;
		//static int selectedPrefab = NO_ENTITY;
		static bool checkBox;
		static std::vector<float> extremeSizes;
		//ImGuiSliderFlags s = 3;
		static float scale[2];
		static float rot[1];
		static float pos[2];
		static float zComp;
		static float color[4];

		static size_t ssRowsVar;
		static size_t ssColumnsVar;
		static float animationSpeedVar;
		static std::unordered_map<std::string, audioType> audioBGMMap;


		// Temporary buffer for renaming object
		static char renameBuffer[128]; // buffer for renaming
		static int draggingIndex;		// variable for drag and drop reordering
		static int renamingIndex;		// to track the object being renamed
		static int newEntityID;         // ID counter for new objects

		//static std::unordered_map<std::string, audioType> audioBGMMap{};
		static std::unordered_map<std::string, textureType> textureMap;
		static std::unordered_map<std::string, spriteSheetType> spriteMap;
		//static std::vector<std::string> objectNames;
		static std::unordered_map<entityType, std::string> objectNames;
		//GLuint loadTexture(fileManagerType);
		//static ImVec2 windowPos, windowSize;
		sceneManagerType& sceneManager;
		systemManagerType& systemManager;
		eventManagerType& eventManager;
		factoryType& componentFactory;
		assetsManagerType& assetsManager;
		commandManagerType commandManager;
	
		currentContextType& currentContext = currentContextType::getInstance();
	};
	//extern HUDSystem* hudSys;
	extern HUDSystem* levelEditor;

}
