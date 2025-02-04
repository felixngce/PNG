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

	void sceneManagerType::update(double dt){
		sceneContextType& sceneContext = currentContextType::getInstance().getSceneContext();

		/*if (sceneContext.getTransitionState() == transitionStateType::kOnExit) {
			sceneContext.accumulatedTransTime += dt;
			if (sceneContext.accumulatedTransTime >= sceneContext.getTransitionTime()) {
				sceneContext.accumulatedTransTime = sceneContext.getTransitionTime();
				changeScene(nextScene);
			}
		}

		if (sceneContext.getTransitionState() == transitionStateType::kOnEnter) {
			sceneContext.accumulatedTransTime -= dt;
			if (sceneContext.accumulatedTransTime <= 0) {
				sceneContext.accumulatedTransTime = 0;
				sceneContext.setTransitionState(transitionStateType::kNone);
			}
		}*/
	}

	std::string sceneManagerType::getCurrentScene() {
		return currentScene;
	}

	/*void sceneManagerType::transitionScene(std::string newScene, double transitionTime) {
		nextScene = newScene;
		currentContextType::getInstance().getSceneContext().setTransitionState(transitionStateType::kOnExit);
		currentContextType::getInstance().getSceneContext().setTransitionTime(transitionTime);
		currentContextType::getInstance().getSceneContext().accumulatedTransTime = 0;
	}*/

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
