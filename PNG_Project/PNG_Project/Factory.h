#pragma once
/* Start Header
*****************************************************************/
/*!
\file Factory.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu
\date	Sept 20, 2024
\brief	This contains implementations of functions required for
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

	/*
		Interface for get, change, create, destroy, manage component data of both active and prefab.
		It encapsulate the function of both component manager and entity manager.
		Programmer only need to access this factory to operate with entity and component
	*/
	class factoryType {
	public:
		/*********************************Factory basic operation************************************
		/*
		\brief
			init function for factory. It load create component Manager, loading prefab and current scene data
		*/
		void init();
		/*
		\brief
			To receive event from imgui and process respective event
		\param event
			The info about the imgui event
		*/
		void processEvent(baseEventType);
		/*
		\brief
			terminate function for component factory
			Serialize the current scene
		*/
		void terminate();

		/*********************************Entity************************************
		/*
		\brief
			Find the avalible ID for new entity
			Add the essential component
		\return
			the Id of the new entity
		*/
		entityType addEntity();
		/*
		\brief
			Add entity by texture
		\return
			the Id of the new entity
		*/
		void addTextureEntity(std::string textureName);
		/*
		\brief
			Clone Entity from existing entity
		\param entityID
			ID of the entity to be cloned
		\return 
			ID of the new entity
		*/
		entityType cloneEntity(entityType);
		/*
		\brief
			Disable the entity and reset the signature of the entity
		\param entityId
			Id of the entity to be deleted
		*/
		void removeEntity(entityType);
		/*
		\brief
			Check whether entity ID is out of bound
		\param entityID
			the ID of the entity to be checked
		\return
			the status of the entity
		*/
		bool entityIsValid(entityType entityID);

		/*
		\brief
			Check whether is inactive or active entity
		\param entityID
			the status of the entity or prefab
		\return
			the status of the entity
		*/
		bool entityIsActive(entityType entityID);
		/*
		\brief
			Get the current active entity count
		\return
			the current active entity count
		*/
		std::size_t getEntityCount();
		/*
		\brief
			Get Max entity possible
		\return
			Max entity possible
		*/
		std::size_t getMaxEntity();
		/*
		\brief
			get the signature of the entity
		\param entityID
			Id of the entity
		\return
			the signature of the entity
		*/
		const signatureType& getSignature(entityType);

		/*********************************Entity Component Data************************************/

		/*
		\brief
			Check whether the entity has the component
		\param entityID
			entity ID
		\bool
			true if component exist
		*/
		template <typename T>
		bool hasComponent(entityType entityID) {
			if (!entityIsActive(entityID)) return false;
			componentIDType componentID = getComponentID<T>();
			signatureType entitySignature = getSignature(entityID);
			return entitySignature.test(static_cast<std::size_t>(componentID));
		}
		
		/*
		\brief	
			Set the data / value for the specific entity, 
			Template type is the type of component
		\param entityID
			entity ID
		\param data
			the data to be set in the entity
		*/
		template<typename T>
		void setComponent(entityType entityID, T data) {
			if (entityManager.getEntityStatus(entityID) != entityStatus::kInactive) {
				componentManager.setData<T>(entityID, std::move(data));
				entityManager.setSignature(entityID, componentManager.getID<T>(), true);
			}
			return;
		}
		//remove the component of entity, T is the type of component. In the testing, test1Type and test2Type = T
		/*
		\brief
			Disable the component of entity by resetting the signature bit
			Template type is the type of component
		\param entityID
			entity ID
		*/
		template<typename T>
		void removeComponent(entityType entityID) {
			entityManager.setSignature(entityID, componentManager.getID<T>(), false);
			return;
		}
		/*
		\brief
			Obtain component data of the entity
			Template type is the type of component
		\param entityID
			entity ID
		\return
			the data of the component of the entity
		*/
		template<typename T>
		const T& getComponentData(entityType entityID) {
			if (entityManager.getSignature(entityID).test(static_cast<std::size_t>(componentManager.getID<T>()))) {
				return componentManager.getData<T>(entityID);
			}
			throw("accessing invalid component");
		}

		/*
		\brief
			Helper function to get component ID to for setting singature
			template type is the component type
		\return
			Component ID
		*/
		template <typename T>
		componentIDType getComponentID() {
			return componentManager.getID<T>();
		}

		/*********************************Scene/ Serialization************************************/
		/*
		\brief
			Save all current entity into scene json file. Serializing scene will disable all active entity
		\param fileName
			std::string, fileName of the json to be saved
		*/
		void serializeAllEntity(std::string);
		/*
		\brief
			Load the scene and enable all the entity in the scene
		\param fileName
			the file name of the json file
		*/
		void deserializeAllEntity(std::string);

		/*********************************Prefab************************************/

		/*
		\brief
			Load Prefab into active entity
		\param prefabName
			the name of the prefab
		\return
			entity ID of the entity created from the prefab
		*/
		entityType loadPrefab(std::string prefabName);

		void loadPrefabGroup(std::string prefabName);
		/*
		\brief
			Save the prefab into json file
		*/
		void savePrefab(entityType entityID, std::string prefabName);
		/*
		\brief
			clone the prefab to active entity
		\param prefabID
			Id of the prefab
		\return
			Id of the new entity
		*/
		entityType usePrefab(prefabIDType);
		/*
		\brief
			clone active entity to prefab
		\param prefabID
			Id of the prefab
		\param prefabName
			the name for the prefab
		\return
			new prefab ID
		*/
		prefabIDType addPrefab(entityType, std::string);
		/*
		\brief
			remove prefab
		\param prefabID
			Id of the prefab
		*/
		void removePrefab(prefabIDType prefabID);
		/*
		\brief
			get the current count of the prefab
		\return
			count of the prefab
		*/
		std::size_t getPrefabCount();
		/*
		\brief
			get the name of the prefab
		\param prefabID
			Id of the prefab
		\return
			name of the prefab
		*/
		std::string getPrefabName(prefabIDType prefabID);

		/*
		\brief
			Set the data / value for the specific prefab,
			Template type is the type of component
		\param prefabID
			prefab ID
		\param data
			the data to be set in the prefab
		*/
		template<typename T>
		void setPrefabComponent(prefabIDType prefabID, T data) {
			componentManager.setData<T>(entityManager.getPrefabArray()[prefabID].entityID, std::move(data));
		}
		/*
		\brief
			Obtain component data of the prefab
			Template type is the type of component
		\param prefabID
			prefab ID
		\return
			the data of the component of the prefab
		*/
		template<typename T>
		const T& getPrefabComponentData(prefabIDType prefabID) {
			entityType prefabEntityID = entityManager.getPrefabArray()[prefabID].entityID;
			if (entityManager.getSignature(prefabEntityID).test(static_cast<std::size_t>(componentManager.getID<T>()))) {
				return componentManager.getData<T>(prefabEntityID);
			}
			throw("Accessing invalid Component");
		}

		/*
		\brief
			Check Whether the prefab have the component
			Template Type is Component Type
		\param prefabID
			prefab ID
		\return
			true if there is component in the prefab
		*/
		template <typename T>
		bool prefabHasComponent(prefabIDType prefabID) {
			entityType prefabEntityID = entityManager.getPrefabArray()[prefabID].entityID;
			return entityManager.getSignature(prefabEntityID).test(static_cast<std::size_t>(componentManager.getID<T>()));
		}


		void addSquareEntity();
		void addTextEntity(textComponentType& textComponentExample);
	private:
		/*********************************Helper************************************/
		/*
		\brief
			Helper function to create new component type and its manager
		\param componentID
			The Id of component type
		*/
		template <typename T>
		void createComponent(componentIDType componentID) {
			componentManager.createComponent<T>(entityManager.getMaxEntity(), componentID);
			return;
		}

		/*
		\brief
			Helper function to serialize 1 entity or prefab
		\param entityObject
			the JSON object that is going to hold the data of the entity
		\param document
			JSON memory allocator to store the data
		\param entityID
			entity ID
		\param isPrefab
			true if the object is prefab and false if other wise
		*/
		void serializeEntity(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, bool);
		/*
		\brief
			Helper function todeserialize 1 entity or prefab
		\param document
			JSON memory allocator that store the data
		\return
			entity ID
		*/
		entityType deserializeEntity(rapidjson::Value& document);
	private:
		//Entity Manager hold the id of the entity and their component signature
		entityManagerType entityManager;
		//Component Manager control all different types of component and their data
		componentManagerType componentManager;
		/// Controls what scene is loaded
		std::string sceneName;

	};
}