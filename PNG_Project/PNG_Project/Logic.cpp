/* Start Header
*****************************************************************/
/*!
\file Logic.cpp
\author Yuen Harriman, Harriman.yuen@digipen.edu, 2301447 (100%)
\par Harriman.yuen@digipen.edu
\date Nov 29, 2024
\brief This contains implementations of Logic System and its related funcgtion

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

		scriptConnectorType::getInstance().init(componentFactory);

		//Instantiate all script entity
		//TODO: Should not put init function. Should be done when refreshing
		//It will check whether the script name in the component match the full class name in c#
		//If yes, class will be instantiate.
		for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
			if (componentFactory.entityIsActive(i) && (getSignature() & componentFactory.getSignature(i)) == getSignature()) {
				const scriptComponentType& script = componentFactory.getComponentData<scriptComponentType>(i);
				scriptEngineType::getInstance().createInstance(i, script.scriptName);
			}
		}
	}
	void logicSystemType::update() {
		double dt = FPSControlType::getInstance().getElapsedTime();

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
		}
	}

	void logicSystemType::terminate() {
	}

	void logicSystemType::processEvent(baseEventType event) {

	}
}