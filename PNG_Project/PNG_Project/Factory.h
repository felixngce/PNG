#pragma once

//Factory that create an object using the entity manager and component manager
//This will be the interface for add/modify object

#include <vector>
#include <memory>

#include "Entity.h"
#include "Component.h"

namespace png {
	class fileManagerType;

	class factoryType {
	public:
		factoryType(fileManagerType& fileManagerRf) : fileManager{fileManagerRf}{}

		//Create new component and its manager
		template <typename T>
		void createComponent(componentIDType componentID) {
			componentManager.createComponent<T>(entityManager.getMaxEntity(), componentID);
			return;
		}
		
		//init function for factory
		void factoryInit();
		//Find the avalible ID for new entity
		entityType addEntity();
		//Clone Entity from existing entity
		entityType cloneEntity(entityType);
		//Delete and free up entity
		void removeEntity(entityType);
		//Get the current entity count
		std::size_t getEntityCount();
		//Get Max entity possible
		const std::size_t& getMaxEntity();
		//Check Signature
		const std::bitset<32>& getSignature(entityType);


		//Get component ID to for settting singature
		template <typename T>
		componentIDType getComponentID() {
			return componentManager.getID<T>();
		}
		//Get all the entity with the specific signature
		std::vector<entityType>getEntitiesWithSignature(signatureType);

		//Set the data/ value for the specific entity, T is the type of component. in the testing, test1Type and test2Type = T
		template<typename T>
		void setComponent(entityType entityID, T data) {
			if (entityManager.validEntity(entityID)) {
				componentManager.setData<T>(entityID, std::move(data));
				entityManager.setSignature(entityID, componentManager.getID<T>(), true);
			}
			return;
		}
		//remove the component of entity, T is the type of component. In the testing, test1Type and test2Type = T
		template<typename T>
		void removeComponent(entityType entityID) {
			componentManager.deleteData<T>(entityID);
			entityManager.setSignature(entityID, componentManager.getID<T>(), false);
			return;
		}
		//Obtain component data of the entity,  T is the type of component. In the testing, test1Type and test2Type = T
		template<typename T>
		const T& getComponentData(entityType entityID) {
			return componentManager.getData<T>(entityID);
		}


		void serializeEntity(entityType);
		void serializeAllEntity();
		entityType deserializeEntity();
		void deserializeAllEntity();

		void addSquareEntity();
		
	private:
		//Entity Manager hold the id of the entity and their component signature
		entityManagerType entityManager;
		//Component Manager control all different types of component and their data
		componentManagerType componentManager;
		//Reference of fileManager. Used for serialization and deserialization
		fileManagerType& fileManager;
	};
}