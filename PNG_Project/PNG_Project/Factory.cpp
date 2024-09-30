#include "Factory.h"

#include "memory"

#include "File.h"

#include "Maths.h"
#include "Window.h"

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
		componentManager.deleteAllData(entityID);
		return;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

	std::vector<entityType*> factoryType::getEntitiesWithSignature(signatureType sig) {
		std::vector<entityType*> entityVec{};
		for(std::size_t i{}; i < entityManager.getMaxEntity(); ++i) {
			if (entityManager.validEntity(i)) {
				entityVec.push_back(&i);
			}
		}
		return entityVec;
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

	void factoryType::addSquareEntity() {
		entityType sqrEntityId{};
		sqrEntityId = addEntity();

		//Randomly generate pos for square
		
		int posX = getRandomInt(50, GLHelper::width - 50);
		int posY = getRandomInt(50, GLHelper::height - 50);

		setComponent<test1Type>(sqrEntityId, {posX, posY});

		//temp
		std::vector<int> testVec = {1, 2, 3, 4};
		test2Type test{ testVec };
		setComponent<test2Type>(sqrEntityId, test);


		std::cout << "Square Entity Data type 1: " << getComponentData<test1Type>(sqrEntityId).x << " " << getComponentData<test1Type>(sqrEntityId).y
			<< " Data type 2: " << getComponentData<test2Type>(sqrEntityId).abc[0];
		
	}

}