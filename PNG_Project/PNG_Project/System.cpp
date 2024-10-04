/*!*************************************************************************
\file   SystemManager.cpp
\author Felix Ng Chin Ee, f.ng, 2301432
\par    f.ng@digipen.edu
\date   03/10/2024

\brief
This file defines the implementation for the systemManagerType and engineSystemType classes. These classes are responsible
for managing different engine systems, such as rendering, and facilitating the initialization, update, and termination of these systems.

The main functionalities include:
- systemManagerType::init: Initializes all systems by creating them and calling their init() method.
- systemManagerType::update: Calls the update() method for all registered systems.
- systemManagerType::terminate: Ensures the termination of all systems by calling their terminate() method.
- engineSystemType::setSignature: Sets the component signature for a system, specifying which components the system is interested in.
- engineSystemType::getSignature: Retrieves the component signature associated with the system.

The code also handles signatures for systems to manage the components they operate on and facilitates system management
in the context of an entity-component-system (ECS) architecture.

**************************************************************************/
#include "Component.h"
#include "Entity.h"
#include "System.h"
#include "Factory.h"
#include "Rendering.h"

namespace png {
	void systemManagerType::init(factoryType& factoryRf, assetsManagerType& assetsManagerRf) {
		std::unique_ptr<renderingSystemType> renderingSystem = std::make_unique<renderingSystemType>(factoryRf, assetsManagerRf);
		
		systemArray.push_back(std::move(renderingSystem));
		for (auto& system : systemArray) {
			system->init();
		}
		return;
	}

	void systemManagerType::update() {
		for (auto& system : systemArray) {
			system->update();
		}
		return;
	}

	void systemManagerType::terminate() {
		for (auto& system : systemArray) {
			system->terminate();
		}
		return;
	}

	void engineSystemType::setSignature(componentIDType componentID) {
		systemSignature.set(static_cast<std::size_t>(componentID));
		return;
	}

	const signatureType& engineSystemType::getSignature() {
		return systemSignature;
	}

	const signatureType& systemManagerType::getSignature(systemIDType) {
		return systemArray[static_cast<std::size_t>(systemIDType::renderingSysID)]->getSignature();
	}

}