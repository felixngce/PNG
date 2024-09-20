#include "Factory.h"

#include "memory"

namespace png {
	void factoryType::factoryInit() {
		createComponent <componentDataType<test1Type>>();
		createComponent<componentDataType<test2Type>>();
		return;
	}

	entityType factoryType::addEntity() {
		return entityManager.createEntity();
	}
	
	void factoryType::removeEntity(entityType entityID) {
		entityManager.destroyEntity(entityID);
		componentManager.deleteAllData(entityID);
		return;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

}