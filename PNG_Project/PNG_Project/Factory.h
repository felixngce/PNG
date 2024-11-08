#pragma once
/* Start Header
*****************************************************************/
/*!
\file Factory.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for
controlling the entity and component creation, deletions, 
serialization and deserialization (Like a factory).
This is the interface (where the other systems will add or 
modify any object.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

//Factory that create an object using the entity manager and component manager
//This will be the interface for add/modify object

#include <vector>
#include <memory>

#include "Entity.h"
#include "Component.h"

namespace png {
	class baseEventType;
	class fileManagerType;

	class factoryType {
	public:
		//Create new component and its manager
		template <typename T>
		void createComponent(componentIDType componentID) {
			componentManager.createComponent<T>(entityManager.getMaxEntity(), componentID);
			return;
		}
		
		//init function for factory
		void init();
		/*
			terminate function for component factory
			Serialize the current scene
		*/
		void terminate();
		//To process event from imgui
		void processEvent(baseEventType);
		//Find the avalible ID for new entity
		entityType addEntity();
		//Clone Entity from existing entity
		entityType cloneEntity(entityType);
		//Delete and free up entity
		void removeEntity(entityType);
		//Check whether is inactive, active entity or prefab
		entityStatus getEntityStatus(entityType entityID);
		//Get the current entity count
		std::size_t getEntityCount();
		//Get Max entity possible
		std::size_t getMaxEntity();
		//Check Signature
		const std::bitset<32>& getSignature(entityType);


		//Get component ID to for setting singature
		template <typename T>
		componentIDType getComponentID() {
			return componentManager.getID<T>();
		}
		////Get all the entity with the specific signature
		//std::vector<entityType>getEntitiesWithSignature(signatureType);

		//Set the data/ value for the specific entity, T is the type of component. in the testing, test1Type and test2Type = T
		template<typename T>
		void setComponent(entityType entityID, T data) {
			if (entityManager.getEntityStatus(entityID) != entityStatus::kInactive) {
				componentManager.setData<T>(entityID, std::move(data));
				entityManager.setSignature(entityID, componentManager.getID<T>(), true);
			}
			return;
		}
		//remove the component of entity, T is the type of component. In the testing, test1Type and test2Type = T
		template<typename T>
		void removeComponent(entityType entityID) {
			entityManager.setSignature(entityID, componentManager.getID<T>(), false);
			return;
		}
		//Obtain component data of the entity,  T is the type of component. In the testing, test1Type and test2Type = T
		template<typename T>
		const T& getComponentData(entityType entityID) {
			if (entityManager.getSignature(entityID).test(static_cast<std::size_t>(componentManager.getID<T>()))) {
				return componentManager.getData<T>(entityID);
			}
			throw("Accessing invalid Component");
		}

		void serializeAllEntity();
		//Save a scenejson file from ImGui Menu
		void saveFile(std::string fileName);
		void deserializeAllEntity(std::string);

		//Load all the template from json
		void loadPrefab();
		//save all the prefab to different json
		void savePrefab();
		//clone the prefab to active entity
		entityType usePrefab(prefabIDType);
		//clone active entity to prefab
		void addPrefab(entityType, std::string);
		//remove prefab
		void removePrefab(prefabIDType);
		//Check whether that is the prefab
		// bool isPrefab(entityType);
		// ////get prefab name (temp)
		// //std::string getPrefabName(entityType);
		// //get the number of prefab
		std::size_t getPrefabCount();
		//Get the prefab array
		
		// void removePrefab(prefabIDType prefabID);
		// //Check whether that is the prefab
		// bool isPrefab(entityType);

		//get prefab name (temp)
		std::string getPrefabName(prefabIDType prefabID);
		//Access to the reference of prefab array
		const std::vector<prefabInfoType>& getPrefabArray();

		void addSquareEntity();
	private:
		void serializeEntity(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, bool);
		entityType deserializeEntity(rapidjson::Value& document);
	private:
		//Entity Manager hold the id of the entity and their component signature
		entityManagerType entityManager;
		//Component Manager control all different types of component and their data
		componentManagerType componentManager;
	};
}