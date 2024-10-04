/* Start Header
*****************************************************************/
/*!
\file Factory.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for 
mass controlling the entity creation, deletions, serialization and 
deserialization (Like a factory).

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Factory.h"

#include "memory"

#include "File.h"

#include "Maths.h"
#include "Window.h"
#include "Matrix3x3.h"

namespace png {
	void factoryType::factoryInit() {
		createComponent<componentDataType<colorComponentType>>(componentIDType::kColor);
		createComponent<componentDataType<positionComponentType>>(componentIDType::kPosition);
		createComponent<componentDataType<xformComponentType>>(componentIDType::kXForm);
		createComponent<componentDataType<velocityComponentType>>(componentIDType::kVelocity);
		deserializeEntity("./grid_1.json");
		deserializeEntity("./grid_2.json");
		deserializeEntity("./grid_3.json");
		deserializeEntity("./grid_4.json");
		deserializeEntity("./object_1.json");
		deserializeEntity("./object_2.json");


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
		
		for (std::size_t i{ 1 }; i < entityManager.getMaxComponent(); ++i) {
			componentIDType componentID = static_cast<componentIDType>(i);
			if (entityManager.checkSignature(entityID, componentID)) {
				componentManager.deleteData(entityID, componentID);
			}
		}
		entityManager.destroyEntity(entityID);
		//
		return;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

	std::vector<entityType> factoryType::getEntitiesWithSignature(signatureType sig) {
		return entityManager.getEntitiesWithSignature(sig);
	}


	std::size_t factoryType::getMaxEntity() {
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
			fileManagerType::getInstance().writeJSON("./object_1.json", document);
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
	entityType factoryType::deserializeEntity(std::string filename) {
		rapidjson::Document document;
		if (fileManagerType::getInstance().readJSON(filename, document)) {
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

		Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
		positionComponentType pos{ posVec };
		setComponent<positionComponentType>(sqrEntityId, pos);

		//Color component
		colorComponentType color{ r, g, b, 1.0f };
		setComponent<colorComponentType>(sqrEntityId, color);

		//velocityComponentType velocity{ Vector2DType{0.0f, 0.0f} };
		//setComponent<velocityComponentType>(sqrEntityId, velocity);

		float scalex = getRandomFloat(0.1f, 0.5f);
		float scaley = getRandomFloat(0.1f, 0.5f);
		//xform component
		Vector2DType scaleVec{ scalex, scaley };
		float rotation = 0.0f;
		xformComponentType xform{ scaleVec,rotation };
		setComponent<xformComponentType>(sqrEntityId, xform);





		
	}

}