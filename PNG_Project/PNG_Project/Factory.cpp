#include "Factory.h"

#include "memory"

#include "File.h"

#include "Maths.h"
#include "Window.h"
#include "Matrix3x3.h"

namespace png {
	void factoryType::factoryInit() {

		createComponent<componentDataType<textureComponentType>>(componentIDType::kTexture);
		createComponent<componentDataType<colorComponentType>>(componentIDType::kColor);
		createComponent<componentDataType<volumeComponentType>>(componentIDType::kVolume);
		createComponent<componentDataType<positionComponentType>>(componentIDType::kPosition);
		createComponent<componentDataType<xformComponentType>>(componentIDType::kXForm);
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
		// 
		
		float posX = getRandomFloat(-0.95f,0.95f);
		float posY = getRandomFloat(-0.95f, 0.95f);

		float r = getRandomFloat(0.0f, 1.0f);
		float g = getRandomFloat(0.0f, 1.0f);
		float b = getRandomFloat(0.0f, 1.0f);

		Vec2 posVec{ static_cast<float>(posX), static_cast<float>(posY) };
		positionComponentType pos{ posVec };
		setComponent<positionComponentType>(sqrEntityId, pos);

		//Color component
		colorComponentType color{ r, g, b, 1.0f };
		setComponent<colorComponentType>(sqrEntityId, color);

		//velocityComponentType velocity{ Vec2{0.0f, 0.0f} };
		//setComponent<velocityComponentType>(sqrEntityId, velocity);

		//xform component
		Vec2 scaleVec{ 0.1f, 0.1f };
		float rotation = 0.0f;
		xformComponentType xform{ scaleVec,rotation };
		setComponent<xformComponentType>(sqrEntityId, xform);





		
	}

}