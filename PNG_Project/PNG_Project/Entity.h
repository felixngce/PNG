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
#include <unordered_map>

#include "Serialization.h"

namespace png {
	enum class componentIDType : std::size_t;

	/*
		Just a number representing the entity, like entityID
	*/
	typedef std::size_t entityType;

	/*
		Id for the prefab.Index for the PrefabArray
	*/
	typedef std::size_t prefabIDType;

	/*
		Additional info for the prefab
		In the factory, component data is placed the same place as regular entity. PrefabInfoType is addional info unique to the prefab
		Using the entityID within prefabInfoType, componentData of the prefab can be accessed and modified.
	*/
	struct prefabInfoType {
		//prefab name user given. Only used for serialization and displaying at imgui
		std::string prefabName{};
		//The corresponding index at the entity array
		entityType entityID;
	};

	/*
		enum that show whether this entity is active entity or prefab
	*/
	enum class entityStatus : std::size_t {
		kInactive,
		kIsActive,
		kIsPrefab
	};

	/*
		Signature that represent different type of entity. Signature represent to component to comprised of
	*/
	typedef std::bitset<32> signatureType;

	/*
		Class that manage the signature of every entity and prefab and their respective ID.
	*/
	class entityManagerType {
	public:
		/*
			Contructor. Resize the data array and signature array to max entity number
		*/
		entityManagerType();

		/*
			accessor for the max entity number allowed
		*/
		std::size_t getMaxEntity();
		/*
			accessor for the max amount of component allowed
		*/
		std::size_t getMaxComponent();

		/*
			find the next empty slot(not used as entity and prefab). Set it as active
		*/
		entityType createEntity();
		/*
			Set the entity as inactive
		*/
		void destroyEntity(entityType entityID);
		/*
			check whether the entity is prefab or active object
		*/
		entityStatus getEntityStatus(entityType entityID);

		/*
		\brief
			set the current active entity to be prefab
		\return
			Prefab ID for the new prefab
		*/
		prefabIDType setPrefab(entityType entityID, std::string prefabName);
		/*
			remove the selected prefab
		*/
		void deletePrefab(prefabIDType prefabID);
		/*
			Accessor to the prefab name 
		*/
		std::string getPrefabName(prefabIDType prefabID);
		
		/*
			When Adding or deleting component, signature of the entity will be set here
		*/
		void setSignature(entityType entityID, componentIDType componentID, bool valid);
		/*
			Check whether the entity consist of the component
		*/
		bool checkSignature(entityType entityID, componentIDType componentID);
		/*
			Accessor of the signature of the entity
		*/
		const std::bitset<32>& getSignature(entityType entityID);

		//std::vector<entityType> getEntitiesWithSignature(signatureType);
		/*
			accessor to the current entity count
		*/
		std::size_t getEntityCount();
		/*
			accessor to the current prefab count
		*/
		std::size_t getPrefabCount();
		/*
			accessor to the reference to the prefab array
		*/
		const std::vector<prefabInfoType>& getPrefabArray();

		/*
			serialize the entity data to the json file
			There is two different serialization for active entity and prefab
		*/
		void serializeEntityData(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType entityID, bool isPrefab);
		/*
			Funtion create the new entity and deserialize the data to it. If the deserialized object is prefab, function will set the newly created object to prefab
		*/
		entityType deserializeEntityData(rapidjson::Value&);

		std::unordered_map<entityType, entityType>& getIdMap() { return localToNewIdMap; }

	private:
		static const std::size_t maxEntityNumber = 5000;
		
		std::vector<entityStatus> entityIDArray;
		std::vector<signatureType> signatureArray;
		std::vector<prefabInfoType> prefabArray;
		std::size_t entityCount;
		//std::size_t prefabCount;

		std::unordered_map<entityType, entityType> localToNewIdMap;
	};
}



