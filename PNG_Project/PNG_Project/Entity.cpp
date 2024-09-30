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

	std::size_t entityManagerType::getMaxComponent() {
		return signatureArray[0].size();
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
		//19 existing entities
		// signatureArray[19] = 0
		//remove enttity 9
		// Get all entities with signature 5


		//takes up 1st empty slot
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

	void entityManagerType::serializeEntity(rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID) {
		rapidjson::Value entity{ rapidjson::kObjectType };

		rapidjson::Value idValue;
		idValue.SetUint64(entityID);
		entity.AddMember("id", idValue, allocator);

		std::string signatureString = signatureArray[entityID].to_string();
		rapidjson::Value signatureValue;
		signatureValue.SetString(signatureString.c_str(), allocator);
		entity.AddMember("signature", signatureValue, allocator);

		document.AddMember("entity", entity, allocator);
		return;
	}

	entityType entityManagerType::deserializeEntity(rapidjson::Document& document) {
		if (!document.HasMember("entity") || !document["entity"].IsObject()) {
			std::cerr << "No Entity Object" << "Function: " << __FUNCSIG__ << std::endl;
		}

		const rapidjson::Value& entity = document["entity"];
		if (!entity.HasMember("id") || !entity["id"].IsUint64()) {
			std::cerr << "No ID" << "Function: " << __FUNCSIG__ << std::endl;
		}
		//Deserialize to next avalible entity slot instead of by entityID
		entityType entityID(createEntity());
		std::cout << "Deserialization: entity ID: " << entityID << std::endl;

		if (!entity.HasMember("signature") || !entity["signature"].IsString()) {
			std::cerr << "No Signature" << "Function: " << __FUNCSIG__ << std::endl;
		}
		std::bitset<32> signatureBit(entity["signature"].GetString());
		signatureArray[entityID] = signatureBit;

		return entityID;
	}

	std::size_t entityManagerType::getEntityCount() {
		return entityCount;
	}
}