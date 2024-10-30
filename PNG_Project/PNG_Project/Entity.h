#pragma once
/* Start Header
*****************************************************************/
/*!
\file Entity.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains declarations of functions required for
the entity class containing creation, deletions, 
serialization and deserialization.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
//This file is define entity class and entity manager

#include <vector>
#include <bitset>

#include "Serialization.h"

namespace png {
	enum class componentIDType : std::size_t;

	//Just a number representing the entity, like entityID
	typedef std::size_t entityType;
	//ID For prefab
	typedef std::size_t prefabIDType;
	//Info realated to the prefab
	struct prefabInfoType {
		bool isPrefab{};
		std::string prefabName{};
		entityType entityID;
	};
	//Signature that represent different type of entity
	typedef std::bitset<32> signatureType;

	//Class that manage the signature of every entity and their respective ID
	class entityManagerType {
	public:
		entityManagerType();

		std::size_t getMaxEntity();
		std::size_t getMaxComponent();

		entityType createEntity();
		void destroyEntity(entityType);
		bool validEntity(entityType);

		void setPrefab(entityType, std::string);
		void deletePrefab(entityType);
		bool isPrefab(entityType);
		std::string getPrefabName(entityType);
		
		void setSignature(entityType, componentIDType, bool);
		bool checkSignature(entityType, componentIDType);
		const std::bitset<32>& getSignature(entityType);

		std::vector<entityType> getEntitiesWithSignature(signatureType);

		std::size_t getEntityCount();
		std::size_t getPrefabCount();
		const std::vector<prefabInfoType>& getPrefabArray();

		void serializeEntityData(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, bool);
		entityType deserializeEntityData(rapidjson::Value&);

	private:
		static const std::size_t maxEntityNumber = 5000;
		
		std::vector<bool> entityIDArray;
		std::vector<signatureType> signatureArray;
		std::vector<prefabInfoType> prefabArray;
		std::size_t entityCount;
		//std::size_t prefabCount;
	};
}