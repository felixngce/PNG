#pragma once

/* Start Header
*****************************************************************/
/*!
\file Component.h
\author Harriman Yuen, 2301447, harriman.yuen (100%)
\par harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains declarations and implementations of classes and 
functions required for the component creation, deletions, serialization 
and deserialization based on the entity data.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
//This file defines the base component manager

#include <vector>
#include <memory>
#include <typeindex>
#include <utility>

#include "Entity.h"
#include "Serialization.h"


#include "Matrix3x3.h"

//debug
#include <iostream>

namespace png {
	//ID for each component, starting from 1
	enum class componentIDType : std::size_t {
		kNone,
		kColor,
		kPosition,
		kXForm,
		kVelocity
	};

	//struct textureComponentType {
	//	//GLuint textureID;
	//	std::string texturePath;
	//};

	struct colorComponentType {
		float r, g, b, a;
	};

	struct volumeComponentType {
		float volume;
	};

	struct positionComponentType {
		Vector2DType pos;
	};

	struct xformComponentType {
		Vector2DType scale;
		float rotation{};
		//pos represents translate
	};

	struct velocityComponentType {
		Vector2DType velocity;
	};
	

	////////////
	
	/*
		Base Class for different type of component array
	*/
	class componentDataBaseType {
	public:
		/*
			destructor
		*/
		virtual ~componentDataBaseType() = default;

		/*
			@brief: Mutator for component ID
			@param:
				componentID
		*/
		virtual void setID(componentIDType) final;

		/*
			Accessor for component ID
		*/
		virtual const componentIDType& getID() final;

		/*
			To get the type of the specific compoennt. Can be used for matching the template type of the data
		*/
		virtual std::type_index getType() const = 0;

		/*
			serialize the data of the component of one entity to the json file
		*/
		virtual void serializeComponent(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType) = 0;

		/*
			deserialize the data of the component from json file and set the data to the data array
		*/
		virtual void deserializeComponent(rapidjson::Value&, entityType) = 0;

		/*
			deserialize the data of the component from json file and set the data to the prefab data array
		*/
		virtual void deserializePrefabComponent(rapidjson::Document&) = 0;

		/*
			clone the component data from one existing entity to another
		*/
		virtual void cloneData(entityType, entityType) = 0;
	private:
		componentIDType componentID{};
	};

	template <typename T>
	class componentDataType : public componentDataBaseType {
	public:
		void dataArrayInit(std::size_t maxSize) {
			dataArray.resize(maxSize);
			return;
		}
		void setData(entityType entityID, T&& data) {
			dataArray[entityID] = std::move(data);
			return;
		}
		const T& getData(entityType entityID) {
			return dataArray[entityID];
		}
		std::type_index getType() const override {
			return typeid(T);
		}
		void serializeComponent(rapidjson::Value& EntityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID) override {
			serialization::serializeComponentData(dataArray[entityID], EntityObject, allocator);
			return;
		}
		void deserializeComponent(rapidjson::Value& entityObject, entityType entityID) override{
			T componentData{};
			serialization::deserializeComponentData(componentData, entityObject);
			setData(entityID, std::move(componentData));
			return;
		}
		void deserializePrefabComponent(rapidjson::Document& document) override {
			T componentData{};
			serialization::deserializeComponentData(componentData, document);
			prefabDataArray.emplace_back(std::move(componentData));
			return;
		}
		void cloneData(entityType dstEntityID, entityType srcEntityID) override{
			T clonedData(getData(srcEntityID));
			setData(dstEntityID, std::move(clonedData));
			return;
		}
	private:
		std::vector<T> dataArray;
		std::vector<T> prefabDataArray;
	};
	
	class componentManagerType {
	public:
		template<typename T>
		void createComponent(std::size_t maxSize, componentIDType componentID) {
			std::unique_ptr<T> componentPointer = std::make_unique<T>();
			componentPointer->setID(componentID);
			componentPointer->dataArrayInit(maxSize);
			this->componentArray.push_back(std::move(componentPointer));
			return;
		}

		template<typename T>
		const componentIDType& getID() {
			for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
				if (component->getType() == typeid(T)) {
					return component->getID();
				}
			}
			throw std::exception("No component found");
		}
		
		template <typename T>
		void setData(entityType entityID, T&& data) {
			std::size_t componentID = static_cast<std::size_t>(this->getID<T>());
			componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(componentArray[componentID - 1].get());
			if (typedComponent == nullptr) {
				throw std::exception("Fail d_casting for entity");
			}
			else {
				typedComponent->setData(entityID, std::move(data));
			}
			return;
		}

		template <typename T>
		const T& getData(entityType entityID) {
			std::size_t componentID = static_cast<std::size_t>(this->getID<T>());
			componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(componentArray[componentID - 1].get());
			if (typedComponent == nullptr) {
				throw std::exception("Fail d_casting for entity");
			}
			
			return typedComponent->getData(entityID);
		}

		void cloneData(componentIDType, entityType dstEntityID, entityType srcEntityID);

		void serilaizeComponent(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, componentIDType);
		void deserializeComponent(rapidjson::Value& document, entityType ID, componentIDType componentID);
		void deserializePrefabComponent(rapidjson::Document&, componentIDType);

	private:
		std::vector<std::unique_ptr<componentDataBaseType>> componentArray;
	};
}