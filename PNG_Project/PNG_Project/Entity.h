#pragma once

//This file is define entity class and entity manager

#include <vector>
#include <bitset>

#include "Serialization.h"

namespace png {
	typedef std::size_t componentIDType;

	//Just a number representing the entity, like entityID
	typedef std::size_t entityType;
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
		
		void setSignature(entityType, componentIDType, bool);
		bool checkSignature(entityType, componentIDType);

		std::size_t getEntityCount();

		void serializeEntity(rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType);
		entityType deserializeEntity(rapidjson::Document&);
	private:
		static const std::size_t maxEntityNumber = 5000;
		
		std::vector<bool> entityIDArray;
		std::vector<signatureType> signatureArray;
		std::size_t entityCount;
		
	};
}