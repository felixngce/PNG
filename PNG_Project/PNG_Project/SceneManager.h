/* Start Header
*****************************************************************/
/*!
\file SceneManager.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu

\date Nov 16, 2024
\brief This contain the class definition of sceneManagerType

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#pragma once

#include <string>

#include "Factory.h"

namespace png{
	class sceneManagerType {
	public:
		sceneManagerType(factoryType& factoryRf) : componentFactory{factoryRf}{}

		/*
		\brief
			Unload the current scene and load the new Scene
		\param newScene
			scene name of new scene
		*/
		void changeScene(const std::string& newScene);

		/*
		\brief
			Unload the current scene and call for the onUnloadScene in c# script
		*/
		void unloadScene();
		/*
		\brief
			load the current scene and call for the onLoadScene in c# script
		\param newScene
			scene name of new scene
		*/
		void loadScene(const std::string& newScene);

		void processEvent(baseEventType event);
	private:
		factoryType& componentFactory;
		std::string currentScene;
	};
}