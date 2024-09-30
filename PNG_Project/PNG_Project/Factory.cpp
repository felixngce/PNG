#include "Factory.h"

#include "memory"

#include "File.h"

#include "Maths.h"
#include "Window.h"
#include "Matrix3x3.h"

namespace png {
	void factoryType::factoryInit() {
		createComponent<componentDataType<positionComponentType>>(componentIDType::kPosition);
		createComponent<componentDataType<xformMatrixComponentType>>(componentIDType::kXFormMatrix);
		createComponent<componentDataType<colorComponentType>>(componentIDType::kColor);
		createComponent<componentDataType<textureComponentType>>(componentIDType::kTexture);
		createComponent<componentDataType<velocityComponentType>>(componentIDType::kVelocity);
		createComponent<componentDataType<volumeComponentType>>(componentIDType::kVolume);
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

	std::vector<entityType> factoryType::getEntitiesWithSignature(signatureType sig) {
		return entityManager.getEntitiesWithSignature(sig);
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

	void factoryType::addSquareEntity() {
		entityType sqrEntityId{};
		sqrEntityId = addEntity();

		//Randomly generate pos for square
		
		int posX = getRandomInt(50, GLHelper::width - 50);
		int posY = getRandomInt(50, GLHelper::height - 50);
		Vec2 posVec{ static_cast<float>(posX), static_cast<float>(posY) };
		positionComponentType pos{ posVec };
		setComponent<positionComponentType>(sqrEntityId, pos);

		colorComponentType color{ 1.0f, 0.0f, 0.0f, 1.0f };
		setComponent<colorComponentType>(sqrEntityId, color);

		velocityComponentType velocity{ Vec2{0.0f, 0.0f} };
		setComponent<velocityComponentType>(sqrEntityId, velocity);

		Matrix3x3 baseM{};
		Matrix3x3::Mtx33Identity(baseM);
		xformMatrixComponentType xform{ baseM };
		setComponent<xformMatrixComponentType>(sqrEntityId, xform);
		//setComponent<xformMatrixComponentType>(sqrEntityId, Matrix3x3::identity());
		//temp
		/*std::vector<int> testVec = {1, 2, 3, 4};
		test2Type test{ testVec };
		setComponent<test2Type>(sqrEntityId, test);*/



		
	}

}