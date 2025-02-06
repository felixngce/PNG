/* Start Header
*****************************************************************/
/*!
\file SceneManager.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Nov 16, 2024
\brief This contain the class definition of sceneManagerType

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file header
#include "SceneManager.h"
#include "Events.h"
#include "CurrentContext.h"

namespace png {
	void sceneManagerType::changeScene(const std::string& newScene) {
		unloadScene();
		loadScene(newScene);
		currentContextType::getInstance().getEditorContext().reloadScript = true;
		currentContextType::getInstance().getEditorContext().reloadIndex = true;
		currentContextType::getInstance().getSceneContext().setTransitionState(transitionStateType::kOnEnter);
		sceneChangeFlag = false;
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

		//invokeOnLoadScene(); //not implemented function

		currentScene = newScene;
	}

	void sceneManagerType::update(){
		sceneContextType& sceneContext = currentContextType::getInstance().getSceneContext();

		if (sceneChangeFlag == true) {
			changeScene(nextScene);
		}
	}

	std::string sceneManagerType::getCurrentScene() {
		return currentScene;
	}

	void sceneManagerType::activateChangeScene(const std::string& newScene){
		sceneChangeFlag = true;
		nextScene = newScene;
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
