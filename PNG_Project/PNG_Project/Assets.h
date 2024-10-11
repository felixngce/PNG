/* Start Header
*****************************************************************/
/*!
\file Assets.h
\author Felix Ng Chin Ee, f.ng@digipen.edu, 2301432 (100%)
\par f.ng@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for
managing all assets

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/#pragma once
#include <memory>
#include <unordered_map>
#include <vector>
#include <typeindex>
#include <iostream>

#include "GraphicsInclude.h"

namespace png {
	enum class assetsEnumType {
		kAssets1,
		kAssets2
	};

	typedef std::size_t assetsIDType;

	struct meshType {
		GLuint vao;
		GLuint vbo;
		GLuint ebo;
		GLuint idxCount;
	};

	struct shaderType {
		GLuint id;
		GLuint vertId;
		GLuint fragId;
	};


	struct textureType {
		GLuint id;
		GLuint quadVAO;
	};

	class assetsBaseType {
	public:
		virtual ~assetsBaseType() = default;
		virtual void setID(assetsIDType) final;
		virtual const assetsIDType& getID() final;
		virtual std::type_index getType() const { return typeid(assetsBaseType); };
	private:
		assetsIDType assetsID;
	};

	template <typename T>
	class assetsType : public assetsBaseType {
	public:
		assetsType() {};
		std::type_index getType() const override {
			return typeid(T);
		}
		void setData(std::string key, T&& data) {
			nameToAssetDataMap[key] = std::move(data);
			return;
		}
		void setData(std::string key, T& data) {
			nameToAssetDataMap[key] = data;
			return;
		}
		const T& getData(const std::string& key) {
			if (nameToAssetDataMap.find(key) == nameToAssetDataMap.end()) {
				throw("Attempt to getData to asset");
			}
			else {
				return nameToAssetDataMap[key];
			}
		}
	private:
		std::unordered_map<std::string, T> nameToAssetDataMap;
	};

	class assetsManagerType {
	public:
		void init();

		~assetsManagerType()
		{
		}

		template<typename T>
		void createAssetsType() {
			//std::unique_ptr<T> assetsPointer = std::make_unique<T>();
			//std::size_t ID = this->assetsTypeArray.size();
			//assetsPointer->setID(ID);
			//this->assetsTypeArray.push_back(std::move(assetsPointer));
			// 
			assetsTypeArray.push_back(T());
			//assetsTypeArray.emplace_back(std::make_unique<T>());
			//assetsTypeArray.back()->setID(assetsTypeArray.size() - 1);
			return;
		}

		template<typename T>
		const assetsIDType& getID() {
			for (std::unique_ptr<assetsBaseType>& assetsArray : assetsTypeArray) {
				if (assetsArray->getType() == typeid(T)) {
					return assetsArray->getID();
				}
			}
			throw("No component found");
		}

		template <typename T>
		const T& getAsset(std::string key) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				throw("Fail d_casting for asset");
			}
			else {
				if (typedAsset->getData(key) == nullptr) {
					throw("Fail getting data for asset");
				}
				else {
					return typedAsset->getData(key);
				}
			}
		}

		template <typename T>
		void addAsset(std::string key, T&& data) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(std::move(asset));
			if (typedAsset == nullptr) {
				throw("Fail d_casting for asset");
			}
			else {
				typedAsset->setData(key, std::move(data));
			}
		}

		template <typename T>
		void addAsset(std::string key, T& data) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(std::move(asset));

			assetsBaseType* t = reinterpret_cast<assetsType<T>*>(&assetsTypeArray[assetsID]);

			if (typedAsset == nullptr) {
				throw("Fail d_casting for asset");
			}
			else {
				t->setData(key, data);
			}
		}

		void terminate()
		{
		}
	private:
		std::vector<assetsBaseType> assetsTypeArray;
	};

}