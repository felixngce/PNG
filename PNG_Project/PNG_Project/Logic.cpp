/* Start Header
*****************************************************************/
/*!
\file	Logic.cpp
\author		Harriman Yuen, 2301447, harriman.yuen
			Yu XiaoTing, 2301512, xiaoting.yu
			Sherrayne Chloe Tay, 2301525, tay.h
			Gabriel Peh, 2301454, peh.j
			Felix Ng Chin Ee, 2301432, f.ng
			Soo En Serene, 2301500, s.enserene
\par		harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu,
			tay.h@digipen.edu,
			peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date		Nov 30, 2024
\
\brief	This file defines logic system to update object
		with the script

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "Logic.h"
#include "ScriptEngine.h"
//#include "FPSControl.h"
#include "Events.h"
#include "Engine.h"

namespace png {
	void logicSystemType::init() {
		setSignature(componentIDType::kPosition);
		setSignature(componentIDType::kScript);

		scriptConnectorType::getInstance().init(componentFactory, assetsManager, sceneManager, audioSystem);

		//Instantiate all script entity
		//TODO: Should not put init function. Should be done when refreshing
		//It will check whether the script name in the component match the full class name in c#
		//If yes, class will be instantiate.
		for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
			if (componentFactory.entityIsActive(i) && (getSignature() & componentFactory.getSignature(i)) == getSignature()) {
				const scriptComponentType& script = componentFactory.getComponentData<scriptComponentType>(i);
				for (auto& leScript : script.referencedEntity) {
					std::cout << "Script values: " << leScript;
				}
				scriptEngineType::getInstance().createInstance(i, script.scriptName);
			}
		}
	}
	void logicSystemType::update() {
		double dt = currentContextType::getInstance().getFPSControl().fixedDT;
#ifdef ENABLE_EDITOR
		//For Hot reload of script
		if (currentContextType::getInstance().getEditorContext().reloadScript) {
			for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
				if (componentFactory.entityIsActive(i) && (getSignature() & componentFactory.getSignature(i)) == getSignature()) {
					const scriptComponentType& script = componentFactory.getComponentData<scriptComponentType>(i);
					scriptEngineType::getInstance().createInstance(i, script.scriptName);
				}
			}

			currentContextType::getInstance().getEditorContext().reloadScript = false;
		}

		for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
			if (componentFactory.entityIsActive(i) && (getSignature() & componentFactory.getSignature(i)) == getSignature()) {
				scriptEngineType::getInstance().instanceOnUpdate(i, dt);
			}

			if (currentContextType::getInstance().getEditorContext().reloadScript) {
				break;
			}

		}
#endif	
	}

	void logicSystemType::terminate() {
	}

	void logicSystemType::processEvent(baseEventType event) {

	}
}
