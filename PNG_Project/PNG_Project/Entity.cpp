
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

		//std::cerr << "Max entity reached";
		ent.addOutput("Max entity reached");
		return SIZE_MAX;
	}

	void entityManagerType::destroyEntity(entityType entityID) {
		entityIDArray[entityID] = false;
		signatureArray[entityID].reset();
		--entityCount;
		return;
	}

	bool entityManagerType::validEntity(entityType entityID) {
		return entityIDArray[entityID];
	}

	void entityManagerType::setSignature(entityType entityID, componentIDType componentID, bool valid) {
		if (!entityIDArray[entityID]) {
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
		if (!entityIDArray[entityID]) {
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

	std::vector<entityType> entityManagerType::getEntitiesWithSignature(signatureType sig) {
		std::vector<entityType> entityVec{};
		for (std::size_t i{}; i < getMaxEntity(); ++i) {
			if ((signatureArray[i] & sig) == sig) {
				entityVec.push_back(i);
			}
		}
		return entityVec;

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
			//std::cerr << "No Entity Object" << "Function: " << __FUNCSIG__ << std::endl;
			ent.addOutput("No Entity Object Function: __FUNCSIG__");

		}

		const rapidjson::Value& entity = document["entity"];
		if (!entity.HasMember("id") || !entity["id"].IsUint64()) {
			//std::cerr << "No ID" << "Function: " << __FUNCSIG__ << std::endl;
			
			ent.addOutput("No ID Function: __FUNCSIG__");

		}
		//Deserialize to next avalible entity slot instead of by entityID
		entityType entityID(createEntity());
		//std::cout << "Deserialization: entity ID: " << entityID << std::endl;
		//std::string o = "Deserialisation: entity ID: %d\n";
		ent.addOutput("Deserialisation: entity ID: ");
		ent.addOutput(std::to_string(entityID));
		ent.addOutput("\n");




		if (!entity.HasMember("signature") || !entity["signature"].IsString()) {
			//std::cerr << "No Signature" << "Function: " << __FUNCSIG__ << std::endl;
			//pngDebug::output("No Signature Function: __FUNCSIG__");
			ent.addOutput("No Signature Function: __FUNCSIG__");


		}
		std::bitset<32> signatureBit(entity["signature"].GetString());
		signatureArray[entityID] = signatureBit;

		return entityID;
	}

	std::size_t entityManagerType::getEntityCount() {
		return entityCount;
	}
}