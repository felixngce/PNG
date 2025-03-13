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
#include "Matrix4x4.h"

namespace png {
	//ID for each component, starting from 1
	enum class componentIDType : std::size_t {
		kNone,
		kColor,
		kPosition,
		kXForm,
		kVelocity,
		kXFormMatrix,
		kTexture,
		kSpriteSheet,
		kBoxCollider2D,
		kScript,
		kName,
		kAnimator,
		kText
	};

	struct nameComponentType {
		std::string name = "";

		bool operator==(const nameComponentType& other) const;
	};

	struct colorComponentType {
		float r;
		float g;
		float b; 
		float a = 1;

		bool operator==(const colorComponentType& other) const;
		bool operator!=(const colorComponentType& other) const;
	};


	
	struct positionComponentType {
		Vector2DType pos;
		size_t layer{};

		bool operator==(const positionComponentType& other) const;
	};

	struct xformComponentType {
		Vector2DType scale{1.f, 1.f};
		float rotation{};
		
		bool operator==(const xformComponentType& other) const;
	};

	struct velocityComponentType {
		Vector2DType velocity;

		bool operator==(const velocityComponentType& other) const;
	};

	struct xformMatrixComponentType {
		Matrix4x4 xformMatrix;
		bool operator==(const xformMatrixComponentType& other) const;

	};

	struct textureComponentType {
		std::string textureName = "Tile_Cracked_Star_Fill";

		bool operator==(const textureComponentType& other) const;
	};

	struct spriteSheetComponentType {
		size_t rows = 1;
		size_t columns = 1;
		float animationSpeed;

		bool operator==(const spriteSheetComponentType& other) const;
		bool operator!=(const spriteSheetComponentType& other) const;
	};

	struct audioComponentType {
		std::string audioName;
		std::string type;
		float volume;
		bool isPlaying;

		bool operator==(const audioComponentType& other) const;

	};
	
	struct boxCollider2DComponentType {		
		float width, height;
		bool isGrid;

		bool operator==(const boxCollider2DComponentType& other) const;
	};

	struct scriptComponentType {
		std::string scriptName = "png.none";
		std::vector<entityType> referencedEntity;

		bool operator==(const scriptComponentType& other) const;
	};

	struct animatorComponentType {
		std::string controller = "testController";

		bool operator==(const animatorComponentType& other) const;
	};
	////////////
	struct textComponentType {
		std::string text;
		std::string ttf;
		bool operator==(const textComponentType& other) const;

	};
	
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
		\brief
			Accessor for component ID
		\return
			component ID
		*/
		virtual const componentIDType& getID() final;

		/*
		\brief
			To get the type of the specific compoennt. Can be used for matching the template type of the data
		\return 
			type of the component
		*/
		virtual std::type_index getType() const = 0;

		/*
		\brief
			serialize the data of the component of one entity to the json file
		\param EntityObject
			rapidjson object that holds the entire entity
		\param document
			JSON memory allocator to store the data
		\param entityID
			entity ID
		*/
		virtual void serializeComponent(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType) = 0;

		/*
		\brief
			deserialize the data of the component from json file and set the data to the data array
		\param entityObject
			rapidjson object that holds the entire entity
		\param entityID
			entity ID
		*/
		virtual void deserializeComponent(rapidjson::Value&, entityType) = 0;

		/*
		\brief
			clone the component data from one existing entity to another
		\param dstEntityID
			the entity ID of the new entity
		\param srcEntityID
			entity Id of entity to be cloned
		*/
		virtual void cloneData(entityType, entityType) = 0;
	private:
		componentIDType componentID{};
	};

	/*
		Class contain the data array for each type of component. Index in the component array should and will
		align with the entity ID.
		template type is different component type
	*/
	template <typename T>
	class componentDataType : public componentDataBaseType {
	public:
		/*
		\brief
			To initialize the data array
		\param maxSize
			max number of entity
		*/
		void dataArrayInit(std::size_t maxSize) {
			dataArray.resize(maxSize);
			return;
		}
		/*
		\brief
			To Set the data to specific index in the data array
		\param entityID
			entity ID of the target
		\param data
			data, data to be stored into the array
		*/
		void setData(entityType entityID, T&& data) {
			dataArray[entityID] = std::move(data);
			return;
		}
		/*
		\brief
			To Set the data to specific index in the data array
		\param entityID
			entity ID of the target
		\return 
			the compoennt data of the entity
		*/
		const T& getData(entityType entityID) {
			return dataArray[entityID];
		}
		/*
		\brief
			Get the type index of the component type
		\return
			type index of the component type
		*/
		std::type_index getType() const override {
			return typeid(T);
		}
		/*
		\brief
			To serialize the data of the specific component of 1 entity
		\param entityObject
			the JSON object that is going to hold the data of the entity
		\param document
			JSON memory allocator to store the data
		\param entityID
			entity ID
		*/
		void serializeComponent(rapidjson::Value& EntityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID) override {
			serialization::serializeComponentData(dataArray[entityID], EntityObject, allocator);
			return;
		}
		/*
		\brief
			To deserialize the data of the specific component of 1 entity
		\param entityObject
			the JSON object that is going to hold the data of the entity
		\param entityID
			Id of the entity
		*/
		void deserializeComponent(rapidjson::Value& entityObject, entityType entityID) override{
			T componentData{};
			serialization::deserializeComponentData(componentData, entityObject);
			setData(entityID, std::move(componentData));
			return;
		}
		/*
		\brief
			To Copy specific component data from 1 entity to another 
		\param dstEntityID
			the ID of the destination entity
		\param srcEntityID
			the ID of the origin entity
		*/
		void cloneData(entityType dstEntityID, entityType srcEntityID) override{
			T clonedData(getData(srcEntityID));
			setData(dstEntityID, std::move(clonedData));
			return;
		}
	private:
		std::vector<T> dataArray;
		std::vector<T> prefabDataArray;
	};
	
	/*
		Class manage different type of component. It manage the request from factory to process the respective component .
	*/
	class componentManagerType {
	public:
		/*
		\brief
			To initialize the template class for the component data array
			Template type is different component type
		\param maxSize
			the max entity allowed
		\param componentID
			component ID
		*/
		template<typename T>
		void createComponent(std::size_t maxSize, componentIDType componentID) {
			std::unique_ptr<T> componentPointer = std::make_unique<T>();
			componentPointer->setID(componentID);
			componentPointer->dataArrayInit(maxSize);
			this->componentArray.push_back(std::move(componentPointer));
			return;
		}

		/*
		\brief
			To get component ID base on the template class type
			Template type is different component type
		\return 
			component ID
		*/
		template<typename T>
		const componentIDType& getID() {
			for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
				if (component->getType() == typeid(T)) {
					return component->getID();
				}
			}
			throw std::exception("No component found");
		}
		
		/*
		\brief
			To set component data to the type of component array
			Template type is different component type
		\param entityID
			entity ID of the target
		\param data
			the component data
		*/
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

		/*
		\brief
			To get component data from the respective component array
			Template type is different component type
		\param entityID
			entity ID of the target
		\return 
			the component data
		*/
		template <typename T>
		const T& getData(entityType entityID) {
			std::size_t componentID = static_cast<std::size_t>(this->getID<T>());
			componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(componentArray[componentID - 1].get());
			if (typedComponent == nullptr) {
				throw std::exception("Fail d_casting for entity");
			}
			
			return typedComponent->getData(entityID);
		}

		/*
		\brief
			clone the selected component data from one existing entity to another
		\param componentID
			the component ID 
		\param dstEntityID
			the entity ID of the new entity
		\param srcEntityID
			entity Id of entity to be cloned
		*/
		void cloneData(componentIDType, entityType dstEntityID, entityType srcEntityID);

		/*
		\brief
			serialize the data of one component of one entity to the json file using the component ID
		\param EntityObject
			rapidjson object that holds the entire entity
		\param document
			JSON memory allocator to store the data
		\param entityID
			entity ID
		\param componentID
			compoennt ID
		*/
		void serilaizeComponent(rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, componentIDType);

		/*
		\brief
			deserialize the data of 1 component from json file and set the data to the data array using the component ID
		\param entityObject
			rapidjson object that holds the entire entity
		\param entityID
			entity ID
		\param componentID
			component ID
		*/
		void deserializeComponent(rapidjson::Value& document, entityType ID, componentIDType componentID);

	private:
		std::vector<std::unique_ptr<componentDataBaseType>> componentArray;
	};
}