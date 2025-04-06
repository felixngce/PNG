/*!************************************************************************
\file   Animation.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   30/11/2024

\brief
This file defines the functions needed for animation.
**************************************************************************/

#include "Animation.h"
#include <vector>

namespace png {

	void animationSystemType::init() {
		setSignature(componentIDType::kTexture);
		for (int i = 0; i < componentFactory.getMaxEntity(); ++i) {
			if (componentFactory.entityIsActive(i) && componentFactory.hasComponent<animatorComponentType>(i)) {
				animatorComponentType controllerComp = componentFactory.getComponentData<animatorComponentType>(i);
				controllerType controller(assetsManager.getAsset<controllerAssetType>(controllerComp.controller));
				controllerMap.insert(std::make_pair(i, std::make_unique<controllerType>(controller)));
			}
		}

	}

	void animationSystemType::update() {
		//std::for_each(controllerMap.begin(), controllerMap.end(), [this](std::pair<const entityType, std::unique_ptr<controllerType>>& controller) {
		//	std::cout << controller.second->getName() << std::endl;
		//	std::cout << controller.second->getCurrentState() << std::endl;
		//});
		static std::string currScene = sceneManager.getCurrentScene();
		if (currScene != sceneManager.getCurrentScene()) {
			controllerMap.clear();
			for (int i = 0; i < componentFactory.getMaxEntity(); ++i) {
				if (componentFactory.entityIsActive(i) && componentFactory.hasComponent<animatorComponentType>(i)) {
					animatorComponentType controllerComp = componentFactory.getComponentData<animatorComponentType>(i);
					controllerType controller(assetsManager.getAsset<controllerAssetType>(controllerComp.controller));
					controllerMap.insert(std::make_pair(i, std::make_unique<controllerType>(controller)));
				}
			}
			currScene = sceneManager.getCurrentScene();
		}


		for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
			//If controller was just added to the entity post init()
			if ((getSignature() & componentFactory.getSignature(i)) == getSignature() && componentFactory.hasComponent<animatorComponentType>(i)) {
				if (controllerMap.find(i) == controllerMap.end()) {
					animatorComponentType controllerComp = componentFactory.getComponentData<animatorComponentType>(i);
					controllerType controller(assetsManager.getAsset<controllerAssetType>(controllerComp.controller));
					controllerMap.insert(std::make_pair(i, std::make_unique<controllerType>(controller)));
				}
			}
		}

		for (auto& controller : controllerMap) {
			controller.second->update(0.016f,assetsManager,componentFactory, controller.first);
		}

	
	}

	void animationSystemType::terminate() {
	}


}