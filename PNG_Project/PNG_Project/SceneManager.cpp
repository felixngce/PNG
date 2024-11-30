/* Start Header
*****************************************************************/
/*!
\file SceneManager.cpp
\author Yuen Harriman, Harriman.yuen@digipen.edu, 2301447 (100%)
\par Harriman.yuen@digipen.edu
\date Nov 29, 2024
\brief This contains implementations of Scene Manager and its related function

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "SceneManager.h"

#include "Events.h"

namespace png {
	void sceneManagerType::changeScene(const std::string& newScene) {
		unloadScene();
		loadScene(newScene);
	}

	void sceneManagerType::unloadScene() {
		//invokeOnUnloadScene();
		
		for (entityType i{}; i < componentFactory.getMaxEntity(); ++i) {
			componentFactory.removeEntity(i);
		}

		currentScene = "";
	}

	void sceneManagerType::loadScene(const std::string& newScene) {
		
		std::string fullpath = "../Extern/Assets/Scene/" + newScene + ".json";
		componentFactory.deserializeAllEntity(fullpath);

		//invokeOnLoadScene();

		currentScene = newScene;
	}

	void sceneManagerType::processEvent(baseEventType event) {
		switch (event.getType())
		{
		{
		case eventType::kDeSerializeScene:
			changeScene("scene_01");
			break;
		}
		default:
			break;
		}
	}
}