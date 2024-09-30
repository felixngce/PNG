#include "Component.h"
#include "Entity.h"
#include "System.h"
#include "Factory.h"
#include "Rendering.h"

namespace png {
	void systemManagerType::init(factoryType& factoryRf) {
		auto renderingSystem = std::make_shared<renderingSystemType>(factoryRf);
		systemArray.push_back(renderingSystem);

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
}