#include "Component.h"
#include "Entity.h"
#include "System.h"
#include "Factory.h"
#include "Rendering.h"

namespace png {
	void systemManagerType::init(factoryType& factoryRf, assetsManagerType& assetsManagerRf) {
		std::unique_ptr<renderingSystemType> renderingSystem = std::make_unique<renderingSystemType>(factoryRf, assetsManagerRf);
		systemArray.push_back(std::move(renderingSystem));

		return;
	}

	void systemManagerType::update() {
		for (auto& system : systemArray) {
			system->update();
		}
		return;
	}

	void systemManagerType::terminate() {
		return;
	}

	void engineSystemType::setSignature(componentIDType componentID) {
		systemSignature.set(static_cast<std::size_t>(componentID));
		return;
	}

	const signatureType& engineSystemType::getSignature() {
		return systemSignature;
	}
}