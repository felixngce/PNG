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
	class HUDSystem {
	public:
		HUDSystem(factoryType& cF, assetsManagerType& ass, sceneManagerType& scene, systemManagerType& sys, eventManagerType& event) : componentFactory{ cF }, sceneManager{ scene }, assetsManager{ ass }, systemManager{ sys }, eventManager{ event }{
		
		}
		int countFilesInPath(const std::filesystem::path& directoryPath);
		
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

	private:
		//GLuint loadTexture(fileManagerType);
		//static ImVec2 windowPos, windowSize;
		sceneManagerType& sceneManager;
		systemManagerType& systemManager;
		eventManagerType& eventManager;
		factoryType& componentFactory;
		assetsManagerType& assetsManager;

		currentContextType& currentContext = currentContextType::getInstance();

	};
	//extern HUDSystem* hudSys;
	extern HUDSystem* levelEditor;

}
