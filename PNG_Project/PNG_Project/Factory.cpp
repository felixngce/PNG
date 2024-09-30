#include "Factory.h"

#include "memory"

#include "File.h"

namespace png {
	void factoryType::factoryInit() {
		createComponent<componentDataType<colorComponentType>>(componentIDType::kColor);
		createComponent<componentDataType<positionComponentType>>(componentIDType::kPosition);
		createComponent<componentDataType<xformMatrixComponentType>>(componentIDType::kXFormMatrix);
		createComponent<componentDataType<velocityComponentType>>(componentIDType::kVelocity);

		return;
	}

	entityType factoryType::addEntity() {
		return entityManager.createEntity();
	}

	entityType factoryType::cloneEntity(entityType entityID) {
		entityType newID(entityManager.createEntity());
		for (std::size_t i = static_cast<std::size_t>(componentIDType::kNone) + 1; i < entityManager.getMaxComponent(); ++i) {
			componentIDType componentID = static_cast<componentIDType>(i);
			if (entityManager.checkSignature(entityID, componentID)) {
				entityManager.setSignature(newID, componentID, true);
				componentManager.cloneData(componentID, newID, entityID);
			}
		}

		return newID;
	}
	
	void factoryType::removeEntity(entityType entityID) {
		entityManager.destroyEntity(entityID);
		componentManager.deleteAllData(entityID);
		return;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

	const std::size_t& factoryType::getMaxEntity() {
		return entityManager.getEntityCount();
	}

	const std::bitset<32>& factoryType::getSignature(entityType entityID) {
		return entityManager.getSignature(entityID);
	}

	void factoryType::serializeEntity(entityType entityID) {
		if (entityManager.validEntity(entityID)) {
			rapidjson::Document document;
			document.SetObject();
			rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
			entityManager.serializeEntity(document, allocator, entityID);
			for (std::size_t i = static_cast<std::size_t>(componentIDType::kNone) + 1; i < entityManager.getMaxComponent(); ++i) {
				componentIDType componentID = static_cast<componentIDType>(i);
				if (entityManager.checkSignature(entityID, componentID)) {
					componentManager.serilaizeComponent(document, allocator, entityID, componentID);
				}
			}
			fileManagerType::getInstance().writeJSON("./test.json", document);
		}
		return;
	}

	//Incomplete
	void factoryType::serializeAllEntity() {
		for (int i{}; i < entityManager.getMaxEntity(); ++i) {
			if (entityManager.validEntity(i)) {
				serializeEntity(i);
			}
		}
	}
	///
	entityType factoryType::deserializeEntity() {
		rapidjson::Document document;
		if (fileManagerType::getInstance().readJSON("./test.json", document)) {
			entityType entityID(entityManager.deserializeEntity(document));
			for (std::size_t i = static_cast<std::size_t>(componentIDType::kNone) + 1; i < entityManager.getMaxComponent(); ++i) {
				componentIDType componentID = static_cast<componentIDType>(i);
				if (entityManager.checkSignature(entityID, componentID)) {
					componentManager.deserializeComponent(document, entityID, componentID);
				}
			}
			return entityID;
		}
		return UINT_MAX;
	}
	/////////////
	void factoryType::deserializeAllEntity() {
		return;
	}

}