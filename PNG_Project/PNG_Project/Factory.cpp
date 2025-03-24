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

#include <memory>

#include "File.h"
#include "Maths.h"
#include "Window.h"
#include "Matrix3x3.h"
#include "Events.h"

namespace png {
	void factoryType::init() {
		createComponent<componentDataType<colorComponentType>>(componentIDType::kColor);
		createComponent<componentDataType<positionComponentType>>(componentIDType::kPosition);
		createComponent<componentDataType<xformComponentType>>(componentIDType::kXForm);
		createComponent<componentDataType<velocityComponentType>>(componentIDType::kVelocity);
		createComponent<componentDataType<xformMatrixComponentType>>(componentIDType::kXFormMatrix);
		createComponent<componentDataType<textureComponentType>>(componentIDType::kTexture);
		createComponent<componentDataType<spriteSheetComponentType>>(componentIDType::kSpriteSheet);
		createComponent<componentDataType<boxCollider2DComponentType>>(componentIDType::kBoxCollider2D);
		createComponent<componentDataType<scriptComponentType>>(componentIDType::kScript);
		createComponent<componentDataType<nameComponentType>>(componentIDType::kName);
		createComponent<componentDataType<animatorComponentType>>(componentIDType::kAnimator);
		createComponent<componentDataType<textComponentType>>(componentIDType::kText);

		return;
	}

	void factoryType::terminate() {
		//serializeAllEntity();
	}

	void factoryType::processEvent(baseEventType event) {
		switch (event.getType())
		{
		case eventType::kAddObjectType: {
			std::size_t currentPrefabCount{};

			for (std::size_t i{}; i < entityManager.getMaxEntity(); i++) {
				if (currentPrefabCount == entityManager.getPrefabCount()) {
					break;
				}
				if (entityManager.getEntityStatus(i) == entityStatus::kIsPrefab) {
					usePrefab(i);
					++currentPrefabCount;
				}
			}
			break;
		}
		{
		case eventType::kDeleteObjectType:
			for (std::size_t i{}; i < entityManager.getMaxEntity(); i++) {
				if (entityManager.getEntityCount() == 0) {
					break;
				}
				if (entityManager.getEntityStatus(i) == entityStatus::kIsActive) {
					removeEntity(i);
				}
			}
			break;
		}
		{
		case eventType::kSerializeScene:
			serializeAllEntity("./scene_01.json");
			for (std::size_t i{}; i < entityManager.getMaxEntity(); i++) {
				if (entityManager.getEntityCount() == 0) {
					break;
				}
				if (entityManager.getEntityStatus(i) == entityStatus::kIsActive) {
					removeEntity(i);
				}
			}
			break;
		}
		{
		case eventType::kDeSerializeScene:
			//deserializeAllEntity("./scene_01.json");

			if (sceneName.empty()) {
				sceneName = "./scene_01.json";
			}
			deserializeAllEntity(sceneName);
			break;
		}
		{
		case eventType::kPlayAudio:
			//try to call audiomgr from here?	
			//will possibly need to create an audio component and use that to call audio
			break;
		}
		default:
			break;
		}
	}

	entityType factoryType::addEntity() {
		entityType newID = entityManager.createEntity();
		setComponent<colorComponentType>(newID, colorComponentType{});
		setComponent<nameComponentType>(newID, nameComponentType{});
		setComponent<positionComponentType>(newID, positionComponentType{});
		setComponent<xformComponentType>(newID, xformComponentType{});
		setComponent<xformMatrixComponentType>(newID, xformMatrixComponentType{});
		setComponent<textureComponentType>(newID, textureComponentType{});
		setComponent<boxCollider2DComponentType>(newID, boxCollider2DComponentType{});
		return newID;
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
		return;
	}

	bool factoryType::entityIsValid(entityType entityID) {
		return entityID < entityManager.getMaxEntity();
	}

	bool factoryType::entityIsActive(entityType entityID) {
		if (entityID >= getMaxEntity()) return false;
		return entityManager.getEntityStatus(entityID) == entityStatus::kIsActive;
	}

	std::size_t factoryType::getEntityCount() {
		return this->entityManager.getEntityCount();
	}

	std::size_t factoryType::getMaxEntity() {
		return entityManager.getMaxEntity();
	}

	const signatureType& factoryType::getSignature(entityType entityID) {
		return entityManager.getSignature(entityID);
	}

	void factoryType::serializeAllEntity(std::string fileName) {
		fileName = "../Extern/Assets/Scene/" + fileName + ".json";
		
		std::size_t sceneEntityCount{};
		
		rapidjson::Document document;
		document.SetObject();
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();

		rapidjson::Value entitiesArray(rapidjson::kArrayType);

		for (int i{}; i < entityManager.getMaxEntity(); ++i) {
			if (sceneEntityCount == entityManager.getEntityCount()) {
				break;
			}
			
			if (entityManager.getEntityStatus(i) == entityStatus::kIsActive) {
				rapidjson::Value entity(rapidjson::kObjectType);
				serializeEntity(entity, allocator, i, false);
				entitiesArray.PushBack(entity, allocator);
				sceneEntityCount++;
			}
		}

		rapidjson::Value entityCountVal;
		entityCountVal.SetUint64(sceneEntityCount);
		document.AddMember("entities list", entitiesArray, allocator);

		//if (sceneName.empty()) {
		//	sceneName = "./scene_01.json";
		//}
		//
		//fileManagerType::getInstance().writeJSON(sceneName, document);
		fileManagerType::getInstance().writeJSON(fileName, document);
	}

	void factoryType::deserializeAllEntity(std::string filename) {
		rapidjson::Document document{};
		fileManagerType::getInstance().readJSON(filename, document);
		if (document.HasMember("entities list") && document["entities list"].IsArray()) {
			rapidjson::Value& entitesArray = document["entities list"];
			for (rapidjson::SizeType i = 0; i < entitesArray.Size(); ++i) {
				rapidjson::Value& entityData = entitesArray[i];
				deserializeEntity(entityData);
			}
		}
		return;
	}

	entityType factoryType::loadPrefab(std::string prefabName) {
		std::string fullPath = "../Extern/Assets/Prefab/" + prefabName + ".json";
		rapidjson::Document document;
		std::cout << "prefab name: " << fullPath << '\n';
		if (fileManagerType::getInstance().readJSON(fullPath, document)) return deserializeEntity(document);
		else return SIZE_MAX;
	}

	void factoryType::loadPrefabGroup(std::string prefabName){

	}

	void factoryType::savePrefab(entityType entityID, std::string prefabName) {
		/*const std::vector<prefabInfoType>& prefabArrayRf = entityManager.getPrefabArray();
		for (std::size_t i{}; i < getPrefabCount(); ++i) {
			std::string fullFileName = "../Extern/Assets/Prefab/" + entityManager.getPrefabName(i) + ".json";
			rapidjson::Document document{};
			document.SetObject();
			rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
			serializeEntity(document, allocator, prefabArrayRf[i].entityID, true);
			fileManagerType::getInstance().writeJSON(fullFileName, document);
		}*/

		std::string fullFileName = "../Extern/Assets/Prefab/" + prefabName + ".json";
		rapidjson::Document document{};
		document.SetObject();
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
		serializeEntity(document, allocator, entityID, true);
		fileManagerType::getInstance().writeJSON(fullFileName, document);
	}

	entityType factoryType::usePrefab(prefabIDType prefabID) {
		entityManager.getPrefabArray()[prefabID].entityID;
		entityType entityID = cloneEntity(entityManager.getPrefabArray()[prefabID].entityID);
		return entityID;
	}

	prefabIDType factoryType::addPrefab(entityType entityID, std::string prefabName) {
		entityType prefabEntityID(cloneEntity(entityID));
		prefabIDType newPrefabID = entityManager.setPrefab(prefabEntityID, prefabName);
		return newPrefabID;
	}

	void factoryType::removePrefab(prefabIDType prefabID) {
		entityManager.deletePrefab(prefabID);
	}

	//bool factoryType::isPrefab(entityType entityID) {
	//	return entityManager.isPrefab(entityID);
	//}

	//std::string factoryType::getPrefabName(entityType entityID) {
	//	if (isPrefab(entityID)) {
	//		return entityManager.getPrefabName(entityID);
	//	}
	//	return "";
	//}

	std::size_t factoryType::getPrefabCount() {
		return entityManager.getPrefabCount();
	}
	
	std::string factoryType::getPrefabName(prefabIDType prefabID) {
		return entityManager.getPrefabName(prefabID);
	}

	/*const std::vector<prefabInfoType>& factoryType::getPrefabArray() {
		return entityManager.getPrefabArray();
	}*/


	void factoryType::serializeEntity(rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID, bool isPrefab) {
		entityManager.serializeEntityData(entityObject, allocator, entityID, isPrefab);
		for (std::size_t i = static_cast<std::size_t>(componentIDType::kNone) + 1; i < entityManager.getMaxComponent(); ++i) {
			componentIDType componentID = static_cast<componentIDType>(i);
			if (entityManager.checkSignature(entityID, componentID)) {
				componentManager.serilaizeComponent(entityObject, allocator, entityID, componentID);
			}
		}
	}

	entityType factoryType::deserializeEntity(rapidjson::Value& entityObject) {
		entityType entityID(entityManager.deserializeEntityData(entityObject));
		for (std::size_t i = static_cast<std::size_t>(componentIDType::kNone) + 1; i < entityManager.getMaxComponent(); ++i) {
			componentIDType componentID = static_cast<componentIDType>(i);
			if (entityManager.checkSignature(entityID, componentID)) {
				componentManager.deserializeComponent(entityObject, entityID, componentID);
			}
		}
		return entityID;
	}

	void factoryType::addSquareEntity() {
		entityType sqrEntityId{};
		sqrEntityId = addEntity();
		std::cout << sqrEntityId << std::endl;

		//Randomly generate pos for square	
		// 
		
		//float posX = getRandomFloat(-0.95f,0.95f);
		//float posY = getRandomFloat(-0.95f, 0.95f);
		
		boxCollider2DComponentType box;
		//Initialise values
		box.width = 0.0f;
		box.height = 0.0f;
		box.isGrid = false;

		//float posX = 0.f;
		//float posY = 0.f;

		float posX = getRandomFloat(-GLHelper::width / 2.f, GLHelper::width / 2.f);
		float posY = getRandomFloat(-GLHelper::height / 2.f, GLHelper::height / 2.f);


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

		//float scalex = getRandomFloat(0.1f, 0.5f);
		//float scaley = getRandomFloat(0.1f, 0.5f);


		float scalex = 1.f;
		float scaley = 1.f;


		//xform component
		Vector2DType scaleVec{ scalex, scaley };
		float rotation = 0.0f;
		xformComponentType xform{ scaleVec,rotation };
		setComponent<xformComponentType>(sqrEntityId, xform);

		xformMatrixComponentType xformMatrix{};
		setComponent<xformMatrixComponentType>(sqrEntityId, xformMatrix);		

		textureComponentType texture{};
		texture.textureName = "Tile_Cracked_Star_Fill";
		setComponent<textureComponentType>(sqrEntityId, texture);

		//spriteSheetComponentType spriteSheet{};
		//spriteSheet.rows = 1;
		//spriteSheet.columns = 1;
		//spriteSheet.animationSpeed = 5.0f;
		//setComponent<spriteSheetComponentType>(sqrEntityId, spriteSheet);


		boxCollider2DComponentType boxCollider{};
		setComponent<boxCollider2DComponentType>(sqrEntityId, boxCollider);

		nameComponentType name{};
		setComponent<nameComponentType>(sqrEntityId, name);
	}

	
	void factoryType::addTextEntity(textComponentType& textComponentExample) {
		entityType sqrEntityId{};
		std::cout << "Adding text entity" << std::endl;
		std::cout << sqrEntityId << std::endl;
		sqrEntityId = addEntity();

		//Randomly generate pos for square	
		// 

		//float posX = getRandomFloat(-0.95f,0.95f);
		//float posY = getRandomFloat(-0.95f, 0.95f);

		boxCollider2DComponentType box;
		//Initialise values
		box.width = 0.0f;
		box.height = 0.0f;
		box.isGrid = false;

		//float posX = 0.f;
		//float posY = 0.f;

		float posX = getRandomFloat(-GLHelper::width / 2.f, GLHelper::width / 2.f);
		float posY = getRandomFloat(-GLHelper::height / 2.f, GLHelper::height / 2.f);


		float r = getRandomFloat(0.0f, 1.0f);
		float g = getRandomFloat(0.0f, 1.0f);
		float b = getRandomFloat(0.0f, 1.0f);

		Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
		positionComponentType pos{ posVec };
		setComponent<positionComponentType>(sqrEntityId, pos);

		//Color component
		colorComponentType color{ r, g, b, 1.0f };
		setComponent<colorComponentType>(sqrEntityId, color);

		float scalex = 1.f;
		float scaley = 1.f;


		//xform component
		Vector2DType scaleVec{ scalex, scaley };
		float rotation = 0.0f;
		xformComponentType xform{ scaleVec,rotation };
		setComponent<xformComponentType>(sqrEntityId, xform);

		xformMatrixComponentType xformMatrix{};
		setComponent<xformMatrixComponentType>(sqrEntityId, xformMatrix);

		textureComponentType texture{};
		texture.textureName = "";
		setComponent<textureComponentType>(sqrEntityId, texture);

		//spriteSheetComponentType spriteSheet{};
		//spriteSheet.rows = 1;
		//spriteSheet.columns = 1;
		//spriteSheet.animationSpeed = 5.0f;
		//setComponent<spriteSheetComponentType>(sqrEntityId, spriteSheet);


		boxCollider2DComponentType boxCollider{};
		setComponent<boxCollider2DComponentType>(sqrEntityId, boxCollider);


		
		setComponent<textComponentType>(sqrEntityId, textComponentExample);
	}
	void factoryType::addTextureEntity(std::string textureToUse) {
		entityType sqrEntityId{};
		sqrEntityId = addEntity();
		//Randomly generate pos for square	
		// 

		//float posX = getRandomFloat(-0.95f,0.95f);
		//float posY = getRandomFloat(-0.95f, 0.95f);

		boxCollider2DComponentType box;
		//Initialise values
		box.width = 0.0f;
		box.height = 0.0f;
		box.isGrid = false;

		//float posX = 0.f;
		//float posY = 0.f;

		float posX = getRandomFloat(-GLHelper::width / 2.f, GLHelper::width / 2.f);
		float posY = getRandomFloat(-GLHelper::height / 2.f, GLHelper::height / 2.f);


		float r = getRandomFloat(0.0f, 1.0f);
		float g = getRandomFloat(0.0f, 1.0f);
		float b = getRandomFloat(0.0f, 1.0f);

		Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
		positionComponentType pos{ posVec };
		pos.layer = 50;
		setComponent<positionComponentType>(sqrEntityId, pos);
		
		//Color component
		colorComponentType color{ r, g, b, 1.0f };
		setComponent<colorComponentType>(sqrEntityId, color);



		//velocityComponentType velocity{ Vector2DType{0.0f, 0.0f} };
		//setComponent<velocityComponentType>(sqrEntityId, velocity);

		//float scalex = getRandomFloat(0.1f, 0.5f);
		//float scaley = getRandomFloat(0.1f, 0.5f);


		float scalex = 1.f;
		float scaley = 1.f;


		//xform component
		Vector2DType scaleVec{ scalex, scaley };
		float rotation = 0.0f;
		xformComponentType xform{ scaleVec,rotation };
		setComponent<xformComponentType>(sqrEntityId, xform);

		xformMatrixComponentType xformMatrix{};
		setComponent<xformMatrixComponentType>(sqrEntityId, xformMatrix);

		textureComponentType texture{};
		texture.textureName = textureToUse;
		setComponent<textureComponentType>(sqrEntityId, texture);

		//spriteSheetComponentType spriteSheet{};
		//spriteSheet.rows = 1;
		//spriteSheet.columns = 1;
		//spriteSheet.animationSpeed = 5.0f;
		//setComponent<spriteSheetComponentType>(sqrEntityId, spriteSheet);


		boxCollider2DComponentType boxCollider{};
		setComponent<boxCollider2DComponentType>(sqrEntityId, boxCollider);

		nameComponentType name{};
		setComponent<nameComponentType>(sqrEntityId, name);
	}


	

}