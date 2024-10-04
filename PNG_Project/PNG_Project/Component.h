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
	////ID for each component, starting from 1
	//typedef std::size_t componentIDType;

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

	class componentDataBaseType {
	public:
		virtual ~componentDataBaseType() = default;
		virtual void setID(componentIDType) final;
		virtual const componentIDType& getID() final;
		virtual void deleteData(entityType) = 0;
		virtual std::type_index getType() const = 0;
		virtual void serializeComponent(rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType) = 0;
		virtual void deserializeComponent(rapidjson::Document&, entityType) = 0;
		virtual void cloneData(entityType, entityType) = 0;
	private:
		componentIDType componentID{};
	};

	template <typename T>
	class componentDataType : public componentDataBaseType {
	public:
		void dataArrayInit(std::size_t maxSize) {
			dataArray.resize(maxSize);
			validDataArray.resize(maxSize);
			return;
		}
		void deleteData(entityType entityID) override {
			validDataArray[entityID] = false;
			return;
		}
		void setData(entityType entityID, T&& data) {
			dataArray[entityID] = std::move(data);
			validDataArray[entityID] = true;
			return;
		}
		const T& getData(entityType entityID) {
			if (!validDataArray[entityID]) {
				throw("Attempt to getData to entity ");
			}
			else {
				return dataArray[entityID];
			}
		}
		bool validData(entityType entityID) {
			return validDataArray[entityID];
		}
		std::type_index getType() const override {
			return typeid(T);
		}
		void serializeComponent(rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID) override {
			serialization::serializeComponentData(dataArray[entityID], document, allocator);
			return;
		}
		void deserializeComponent(rapidjson::Document& document, entityType entityID) override{
			T componentData{};
			serialization::deserializeComponentData(componentData, document);
			setData(entityID, std::move(componentData));
			return;
		}
		void cloneData(entityType dstEntityID, entityType srcEntityID) override{
			T clonedData(getData(srcEntityID));
			setData(dstEntityID, std::move(clonedData));
			return;
		}
	private:
		std::vector<T> dataArray;
		std::vector<bool> validDataArray;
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
			std::cerr << "No component found " << ".Function: " << __FUNCSIG__ << std::endl;
			throw std::exception("Failed Value");
		}

		template<typename T>
		void deleteData(entityType entityID) {
			for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
				if (component->getType() == typeid(T)) {
					component->deleteData(entityID);
					return;
				}
			}
			std::cerr << "No component found " << ".Function: " << __FUNCSIG__ << std::endl;
			return;
		}

		void deleteData(entityType, componentIDType);
		
		template <typename T>
		void setData(entityType entityID, T&& data) {
			std::size_t componentID = static_cast<std::size_t>(this->getID<T>());
			std::cout << "Component ID: " << componentID << " Arr size: " << componentArray.size() << std::endl;
			std::unique_ptr<componentDataBaseType>& component = componentArray[componentID - 1];
			componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(component.get());
			if (typedComponent == nullptr) {
				std::cerr << "Fail d_casting for entity " << entityID << ".Function: " << __FUNCSIG__ << std::endl;
			}
			else {
				typedComponent->setData(entityID, std::move(data));
			}
			return;
		}

		template <typename T>
		const T& getData(entityType entityID) {
			std::size_t componentID = static_cast<std::size_t>(this->getID<T>());
			std::unique_ptr<componentDataBaseType>& component = componentArray[componentID - 1];
			componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(component.get());
			if (typedComponent == nullptr) {
				std::cerr << "Fail d_casting for entity " << entityID << ".Function: " << __FUNCSIG__ << std::endl;
			}
			else {
				if (typedComponent->validData(entityID)) {
					return typedComponent->getData(entityID);
				}
			}

			throw std::exception("Failed Value");

			//const T& failValue{};
			//return failValue;
		}

		void cloneData(componentIDType, entityType dstEntityID, entityType srcEntityID);

		void serilaizeComponent(rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, componentIDType);
		void deserializeComponent(rapidjson::Document&, entityType, componentIDType);

	private:
		std::vector<std::unique_ptr<componentDataBaseType>> componentArray;
	};
}