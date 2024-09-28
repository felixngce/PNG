#pragma once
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
		std::vector<unsigned char> data;
	};

	class assetsBaseType {
	public:
		~assetsBaseType() = default;
		virtual void setID(assetsIDType) final;
		virtual const assetsIDType& getID() final;
		virtual std::type_index getType() const = 0;
	private:
		assetsIDType assetsID;
	};

	template <typename T>
	class assetsType : public assetsBaseType {
	public:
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
				std::cerr << "Attempt to getData to asset " << key << ". Function: " << __FUNCSIG__ << std::endl;
				const T& failValue{};
				return failValue;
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

		static assetsManagerType& getInstance() {
			static assetsManagerType instance;
			return instance;
		}

		template<typename T>
		void createAssetsType() {
			std::unique_ptr<T> assetsPointer = std::make_unique<T>();
			std::size_t ID = this->assetsTypeArray.size();
			assetsPointer->setID(ID);
			this->assetsTypeArray.push_back(std::move(assetsPointer));
			return;
		}

		template<typename T>
		const assetsIDType& getID() {
			for (std::unique_ptr<assetsBaseType>& assetsArray : assetsTypeArray) {
				if (assetsArray->getType() == typeid(T)) {
					return assetsArray->getID();
				}
			}
			std::cerr << "No component found " << ".Function: " << __FUNCSIG__ << std::endl;
			return 0;
		}

		template <typename T>
		const T& getAsset(std::string key) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID - 1];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				std::cerr << "Fail d_casting for asset " << key << ".Function: " << __FUNCSIG__ << std::endl;
			}
			else {
				if (typedAsset->getData(key) == nullptr)
					std::cerr << "Fail getting data for asset " << key << ".Function: " << __FUNCSIG__ << std::endl;
				else
					return typedAsset->getData(key);
			}
		}

		template <typename T>
		void setAsset(std::string key, T&& data) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID - 1];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				std::cerr << "Fail d_casting for asset " << key << ".Function: " << __FUNCSIG__ << std::endl;
			}
			else {
				typedAsset->setData(key, std::move(data));
			}
		}

		template <typename T>
		void setAsset(std::string key, T& data) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID - 1];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				std::cerr << "Fail d_casting for asset " << key << ".Function: " << __FUNCSIG__ << std::endl;
			}
			else {
				typedAsset->setData(key, data);
			}
		}

		void terminate();
	private:
		assetsManagerType() = default;
		std::vector<std::unique_ptr<assetsBaseType>> assetsTypeArray;
	};

}