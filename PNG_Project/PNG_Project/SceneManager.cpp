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