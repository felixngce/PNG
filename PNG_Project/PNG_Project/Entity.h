#pragma once

//This file is define entity class and entity manager

#include <vector>
#include <bitset>

//#include "Component.h"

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

		entityType createEntity();
		void destroyEntity(entityType);
		bool validEntity(entityType);
		
		void setSignature(entityType, componentIDType, bool);
		bool checkSignature(entityType, componentIDType);

		std::size_t getEntityCount();
	private:
		static const std::size_t maxEntityNumber = 5000;
		
		std::vector<bool> entityIDArray;
		std::vector<signatureType> signatureArray;
		std::size_t entityCount;
		
	};
}