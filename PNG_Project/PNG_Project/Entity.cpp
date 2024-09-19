#include "Entity.h"

//Debug
#include <iostream>

namespace png {
	entityManagerType::entityManagerType() : entityIDArray{}, signatureArray{}, entityCount {} {
		entityIDArray.resize(maxEntityNumber);
		signatureArray.resize(maxEntityNumber);
	}

	std::size_t entityManagerType::getMaxEntity() {
		return maxEntityNumber;
	}

	entityType entityManagerType::createEntity() {
		for (std::size_t i{}; i < maxEntityNumber; ++i) {
			if (!entityIDArray[i]) {
				++entityCount;
				entityIDArray[i] = true;
				return i;
			}
		}

		std::cerr << "Max entity reached";
		return SIZE_MAX;
	}

	void entityManagerType::destroyEntity(entityType entityID) {
		entityIDArray[entityID] = false;
		signatureArray[entityID].reset();
		--entityCount;
		return;
	}

	bool entityManagerType::validEntity(entityType entityID) {
		return entityIDArray[entityID];
	}

	void entityManagerType::setSignature(entityType entityID, componentIDType componentID, bool valid) {
		if (!entityIDArray[entityID]) {
			std::cerr << "Attempt to set signature for invalid entity: Entity " << entityID << ". Function: " << __FUNCSIG__;
		}
		else {
			if (valid) {
				signatureArray[entityID].set(componentID);
			}
			else {
				signatureArray[entityID].reset(componentID);
			}
		}
		return;
	}

	bool entityManagerType::checkSignature(entityType entityID, componentIDType componentID) {
		if (!entityIDArray[entityID]) {
			std::cerr << "Attempt to check signature for invalid entity: Entity " << entityID << ". Function: " << __FUNCSIG__;
			return false;
		}
		else {
			return signatureArray[entityID].test(componentID);
		}
	}

	std::size_t entityManagerType::getEntityCount() {
		return entityCount;
	}
}