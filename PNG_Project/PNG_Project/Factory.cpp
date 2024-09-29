#include "Factory.h"

#include "memory"

#include "File.h"

namespace png {
	void factoryType::factoryInit() {
		createComponent<componentDataType<test1Type>>();
		createComponent<componentDataType<test2Type>>();
		return;
	}

	entityType factoryType::addEntity() {
		return entityManager.createEntity();
	}

	entityType factoryType::cloneEntity(entityType entityID) {
		entityType newID(entityManager.createEntity());
		for (std::size_t i{ 1 }; i < entityManager.getMaxComponent(); ++i) {
			if (entityManager.checkSignature(entityID, i)) {
				entityManager.setSignature(newID, i, true);
				componentManager.cloneData(i, newID, entityID);
			}
		}

		return newID;
	}
	
	void factoryType::removeEntity(entityType entityID) {
		entityManager.destroyEntity(entityID);
		for (std::size_t i{ 1 }; i < entityManager.getMaxComponent(); ++i) {
			if (entityManager.checkSignature(entityID, i)) {
				componentManager.deleteData(entityID, i);
			}
		}
		return;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

	void factoryType::serializeEntity(entityType entityID) {
		if (entityManager.validEntity(entityID)) {
			rapidjson::Document document;
			document.SetObject();
			rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
			entityManager.serializeEntity(document, allocator, entityID);
			for (std::size_t i{ 1 }; i < entityManager.getMaxComponent(); ++i) {
				if (entityManager.checkSignature(entityID, i)) {
					componentManager.serilaizeComponent(document, allocator, entityID, i);
				}
			}
			fileManager.writeJSON("./test.json", document);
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
		if (fileManager.readJSON("./test.json", document)) {
			entityType entityID(entityManager.deserializeEntity(document));
			for (std::size_t i{ 1 }; i < entityManager.getMaxComponent(); ++i) {
				if (entityManager.checkSignature(entityID, i)) {
					componentManager.deserializeComponent(document, entityID, i);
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