/* Start Header
*****************************************************************/
/*!
\file Entity.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
Main functions and implementation of the entity system

\co-author Soo En Serene, s.enserene
\par s.enserene@digipen.edu
Minor changes - Uses of std::cout changed

\date Sept 20, 2024
\brief This contains implementations of functions required for
the entity creation, deletions, serialization and deserialization.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Entity.h"

//Debug
#include "Debug.h"
#include <string>
#include <vector>

namespace png {
	std::vector<std::string> vectorOfStr = {};
	std::string str = {};
	pngDebug::EntityDetails& ent = pngDebug::EntityDetails::getOutput();

	entityManagerType::entityManagerType() : entityIDArray{}, signatureArray{}, prefabArray{}, entityCount{} {
		entityIDArray.resize(maxEntityNumber);
		signatureArray.resize(maxEntityNumber);
		//prefabArray.resize(maxEntityNumber);
	}

	std::size_t entityManagerType::getMaxEntity() {
		return maxEntityNumber;
	}

	std::size_t entityManagerType::getMaxComponent() {
		return signatureArray[0].size();
	}

	entityType entityManagerType::createEntity() {
		for (std::size_t i{}; i < maxEntityNumber; ++i) {
			if (entityIDArray[i] == entityStatus::kInactive) {
				++entityCount;
				entityIDArray[i] = entityStatus::kIsActive;
				return i;
			}
		}
		throw("Max entity reached");
	}

	void entityManagerType::destroyEntity(entityType entityID) {
		if (entityIDArray[entityID] == entityStatus::kIsActive) {
			entityIDArray[entityID] = entityStatus::kInactive;
			signatureArray[entityID].reset();
			--entityCount;
		}
		return;
	}

	entityStatus entityManagerType::getEntityStatus(entityType entityID) {
		return entityIDArray[entityID];
	}

	prefabIDType entityManagerType::setPrefab(entityType entityID, std::string prefabName) {
		/*prefabArray[entityID].isPrefab = true;
		prefabArray[entityID].prefabName = prefabName;*/
		//++prefabCount;
		/*prefabInfoType newPrefabInfo{ true, prefabName, entityID };
		prefabArray.emplace_back(std::move(newPrefabInfo));
		entityIDArray[entityID] = false;
		prefabArray[entityID].prefabName = prefabName;*/

		//++prefabCount;
		prefabInfoType newPrefab{ prefabName, entityID };
		prefabArray.push_back(std::move(newPrefab));
		entityIDArray[entityID] = entityStatus::kIsPrefab;
		--entityCount;
		
		/*
		*/
		return getPrefabCount() - 1;
	}

	void entityManagerType::deletePrefab(prefabIDType prefabID) {
		/*prefabArray[entityID].isPrefab = false;
		prefabArray[entityID].prefabName = "";*/
		//--prefabCount;
		prefabArray.erase(prefabArray.begin() + prefabID);
	}

	//bool entityManagerType::isPrefab(entityType entityID) {
	//	for (std::size_t i{}; i < getPrefabCount(); ++i) {
	//		if (prefabArray[i].entityID == entityID) {
	//			return true;
	//		}
	//	}
	//	return false;
	//	/*entityIDArray[prefabArray[prefabID].entityID] = entityStatus::kInactive;
	//	prefabArray.erase(prefabArray.begin() + prefabID);*/

	//}
	//bool entityManagerType::isPrefab(entityType entityID) {
	//	return entityIDArray[entityID] == entityStatus::kIsPrefab;
	//}

	// bool entityManagerType::isPrefab(entityType entityID) {
	// 	return entityIDArray[entityID] == entityStatus::kIsPrefab;
	// }

	std::string entityManagerType::getPrefabName(prefabIDType prefabID) {
		return prefabArray[prefabID].prefabName;
	}

	void entityManagerType::setSignature(entityType entityID, componentIDType componentID, bool valid) {
		if (entityIDArray[entityID] == entityStatus::kInactive) {
			//std::cerr << "Attempt to set signature for invalid entity: Entity " << entityID << ". Function: " << __FUNCSIG__;
			//pngDebug::output("Attempt to set signature for invalid entity: Entity %d. Function: __FUNCSIG__", entityID);
			ent.addOutput("Attempt to set signature for invalid entity: Entity ");
			ent.addOutput(std::to_string(entityID));
			ent.addOutput(".Function: __FUNCSIG__");
				
		}
		else {
			std::size_t castedComponentID = static_cast<std::size_t>(componentID);
			if (valid) {
				signatureArray[entityID].set(castedComponentID);
			}
			else {
				signatureArray[entityID].reset(castedComponentID);
			}
		}
		return;
	}

	bool entityManagerType::checkSignature(entityType entityID, componentIDType componentID) {
		if (entityIDArray[entityID] == entityStatus::kInactive) {
			//std::cerr << "Attempt to check signature for invalid entity: Entity " << entityID << ". Function: " << __FUNCSIG__;
//			pngDebug::output(entityID, "Attempt to set signature for invalid entity: %d Function: __FUNCSIG__");
			ent.addOutput("Attempt to set signature for invalid entity: Entity ");
			ent.addOutput(std::to_string(entityID));
			ent.addOutput(".Function: __FUNCSIG__");

			return false;
		}
		else {
			std::size_t castedComponentID = static_cast<std::size_t>(componentID);
			return signatureArray[entityID].test(castedComponentID);
		}
	}

	const std::bitset<32>& entityManagerType::getSignature(entityType entityID) {
		return signatureArray[entityID];
	}

	/*std::vector<entityType> entityManagerType::getEntitiesWithSignature(signatureType sig) {
		std::vector<entityType> entityVec{};
		for (std::size_t i{}; i < getMaxEntity(); ++i) {
			if ((signatureArray[i] & sig) == sig) {
				entityVec.push_back(i);
			}
		}
		return entityVec;
	}*/

	std::size_t entityManagerType::getEntityCount() {
		return entityCount;
	}

	std::size_t entityManagerType::getPrefabCount() {
		return prefabArray.size();
	}

	const std::vector<prefabInfoType>& entityManagerType::getPrefabArray() {
		return prefabArray;
	}

	void entityManagerType::serializeEntityData(rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID, bool isPrefab) {
		rapidjson::Value item{ rapidjson::kObjectType };
		
		std::string signatureString = signatureArray[entityID].to_string();
		rapidjson::Value signatureValue;
		signatureValue.SetString(signatureString.c_str(), allocator);
		item.AddMember("signature", signatureValue, allocator);
		
		if (isPrefab) {
			/*prefabIDType prefabID{};
			for (std::size_t i{}; i < prefabArray.size(); ++i) {
				if (prefabArray[i].entityID == entityID) {
					prefabID = i;
					break;
				}
			}
			std::string prefabName = getPrefabName(prefabID);
			rapidjson::Value prefabNameValue{};
			prefabNameValue.SetString(prefabName.c_str(), allocator);
			item.AddMember("name", prefabNameValue, allocator);*/
			entityObject.AddMember("prefab", item, allocator);
		}
		else {
			rapidjson::Value idValue;
			idValue.SetUint64(entityID);
			item.AddMember("id", idValue, allocator);
			entityObject.AddMember("entity", item, allocator);
		}

		return;
	}

	entityType entityManagerType::deserializeEntityData(rapidjson::Value& entityObject) {
		localToNewIdMap.clear();
		
		rapidjson::Value item{};
		entityType entityID(createEntity());
		if (entityObject.HasMember("entity") && entityObject["entity"].IsObject()) {
			item = entityObject["entity"];
			if (!item.HasMember("id") || !item["id"].IsUint64()) {
				throw("dersilize entity id error");
			}
			localToNewIdMap[item["id"].GetUint64()] = entityID;
		}
		else if (entityObject.HasMember("prefab") && entityObject["prefab"].IsObject()) {
			item = entityObject["prefab"];
			//if (!item.HasMember("name") || !item["name"].IsString()) {
			//	throw("dersilize Prefab name error");
			//}
			//else {
			//	//std::string prefabName = item["name"].GetString();
			//	//setPrefab(entityID, prefabName);
			//}
		}
		else {
			throw("dserialize entity error");
		}
		
		if (!item.HasMember("signature") || !item["signature"].IsString()) {
			ent.addOutput("No Signature Function: __FUNCSIG__");
		}
		std::bitset<32> signatureBit(item["signature"].GetString());
		signatureArray[entityID] = signatureBit;

		return entityID;
	}
}