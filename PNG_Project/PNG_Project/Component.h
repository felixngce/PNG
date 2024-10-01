#pragma once

//This file define the base component manager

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
		kTexture,
		kColor,
		kVolume,
		kPosition,
		kXForm,
		kXFormMatrix,
		kVelocity
	};

	//Test component
	struct test1Type {
		int x, y;
	};

	struct test2Type {
		std::vector<int> abc{};
	};

	struct textureComponentType {
		//GLuint textureID;
		std::string texturePath;
	};

	struct colorComponentType {
		float r, g, b, a;
	};

	struct volumeComponentType {
		float volume;
	};

	struct positionComponentType {
		Vec2 pos;
	};

	struct xformComponentType {
		Vec2 scale;
		float rotation;
		//pos represents translate
	};

	struct xformMatrixComponentType {
		Matrix3x3 xformMatrix;
	};

	struct velocityComponentType {
		Vec2 velocity;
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
				std::cerr << "Attempt to getData to entity " << entityID << ". Function: " << __FUNCSIG__ << std::endl;
				const T& failValue{};
				return failValue;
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
			//serialization::serializeComponentData(dataArray[entityID], document, allocator);
			return;
		}
		void deserializeComponent(rapidjson::Document& document, entityType entityID) override{
			T componentData{};
			//serialization::deserializeComponentData(componentData, document);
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
			std::size_t ID = this->componentArray.size() + 1;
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
			return componentIDType::kNone;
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
		
		//TODO: have deleteData function overload using componentID instead of the type
		//TODO: delete all data should reference to the signature instead of iterate through data array
		
		void deleteAllData(entityType);
		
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

			const T& failValue{};
			return failValue;
		}

		void cloneData(componentIDType, entityType dstEntityID, entityType srcEntityID);

		void serilaizeComponent(rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&, entityType, componentIDType);
		void deserializeComponent(rapidjson::Document&, entityType, componentIDType);

	private:
		std::vector<std::unique_ptr<componentDataBaseType>> componentArray;
	};
}