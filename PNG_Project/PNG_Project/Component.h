#pragma once

//This file define the base component manager

#include <vector>
#include <memory>
#include <typeindex>

#include "Entity.h"

//debug
#include <iostream>

namespace png {
	typedef std::size_t componentIDType;

	//Test component
	struct test1Type {
		int x, y;
	};

	struct test2Type {
		std::vector<int> abc{};
	};

	////////////

	class componentDataBaseType {
	public:
		virtual ~componentDataBaseType() = default;
		virtual void setID(componentIDType) final;
		virtual const componentIDType& getID() final;
		virtual void deleteData(entityType) = 0;
		virtual std::type_index getType() const = 0;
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
		void setData(entityType entityID, T data) {
			dataArray[entityID] = data;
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
	private:
		std::vector<T> dataArray;
		std::vector<bool> validDataArray;
	};
	
	class componentManagerType {
	public:
		template<typename T>
		void createComponent(std::size_t maxSize) {
			std::unique_ptr<T> componentPointer = std::make_unique<T>();
			std::size_t ID = this->componentArray.size() + 1;
			componentPointer->setID(ID);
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
			return 0;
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
		
		void deleteAllData(entityType);
		
		template <typename T>
		void setData(entityType entityID, T data) {
			for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
				if (component->getType() == typeid(T)) {
					componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(component.get());
					if (typedComponent == nullptr) {
						std::cerr << "Fail d_casting for entity " << entityID  << ".Function: " << __FUNCSIG__ << std::endl;
					}
					else {
						typedComponent->setData(entityID, data);
					}
					return;
				}
			}
			std::cerr << "No component found" << ".Function: " << __FUNCSIG__ << std::endl;
			return;
		}
		template <typename T>
		const T& getData(entityType entityID) {
			for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
				if (component->getType() == typeid(T)) {
					componentDataType<T>* typedComponent = dynamic_cast<componentDataType<T>*>(component.get());
					if (typedComponent == nullptr) {
						std::cerr << "Fail d_casting for entity " << entityID << ".Function: " << __FUNCSIG__ << std::endl;
						break;
					}
					else {
						if (typedComponent->validData(entityID)) {
							return typedComponent->getData(entityID);
						}
						break;
					}
				}
			}
			std::cerr << "No component found" << ".Function: " << __FUNCSIG__ << std::endl;
			const T& failValue{};
			return failValue;
		}
	private:
		std::vector<std::unique_ptr<componentDataBaseType>> componentArray;
	};
}