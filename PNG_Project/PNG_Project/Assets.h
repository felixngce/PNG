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
*****************************************************************/
#pragma once
#include <memory>
#include <unordered_map>
#include <vector>
#include <typeindex>
#include <iostream>
#include <filesystem>

#include "GraphicsInclude.h"
#include "Debug.h"
#include "stb_image.h"
#include "stb_image_write.h"
#include "Audio.h"
#include "File.h"
#include "Serialization.h"
#include "Controller.h"

namespace png {

	typedef std::size_t assetsIDType;

	struct meshType {
		GLuint vao;
		GLuint vbo;
		GLuint ebo;
		GLuint idxCount;
	};
	struct audioType {
		enum soundType {
			BGM,
			SFX
		};
		std::string audioFileName{};
		FMOD::Sound* sound{};
		soundType type = SFX;
		float volume{};

	};
	struct shaderType {
		GLuint id;
		GLuint vertId;
		GLuint fragId;
	};

	//Max can have 20 texture at the same 
	struct textureType {
		GLuint id;
		GLuint quadVAO;
		int width;
		int height;
	};

	struct spriteSheetType {
		std::string spriteSheetName;
		std::map<std::string, textureType> spriteMap;
		textureType spriteSheetTexture;
		int rows;
		int columns;
		std::time_t lastModifiedTime;
	};

	struct fontType {
		std::string fontFile;
	};

	struct controllerAssetType {
		std::string controllerName;
		std::string entryState;
		std::vector<parameterControllerType> parameters;
		std::vector<stateControllerType> states;
	};


	class assetsBaseType {
	public:
		virtual ~assetsBaseType() = default;
		virtual void setID(assetsIDType) final;
		virtual const assetsIDType& getID() final;
		
		virtual void unloadAllAssets() = 0;

		virtual std::type_index getType() const = 0;
	private:
		assetsIDType assetsID{};
	};

	template <typename T>
	class assetsType : public assetsBaseType {
	public:
		/*
			Unload all assets in the map
		*/
		void unloadAllAssets() override {
			for (auto pair = nameToAssetDataMap.begin(); pair != nameToAssetDataMap.end(); ++pair) {
				unloadAsset(pair->second);
			}
		}

		/*/ 
			get the type index of the assets type
		*/
		std::type_index getType() const override {
			return typeid(T);
		}

		/*
			add the asset struct into map
			Prevent replacing asset with same name. Done at the manager 
		*/
		void pushAsset(std::string key, T&& asset) {
			nameToAssetDataMap[key] = std::move(asset);
			return;
		}

		T& getData(const std::string& key) {
			if (nameToAssetDataMap.find(key) == nameToAssetDataMap.end()) {
				throw("Attempt to getData to asset");
			}
			else {
				return nameToAssetDataMap[key];
			}
		}

		bool haveAsset(std::string key) {
			return nameToAssetDataMap.find(key) != nameToAssetDataMap.end();
		}

		std::size_t getAssetCount()const {
			return nameToAssetDataMap.size();
		}

		const std::unordered_map<std::string, T>& getAllAssets() const {
			return nameToAssetDataMap;
		}
		std::unordered_map<std::string, T>& getAllEditableAssets() {
			return nameToAssetDataMap;
		}

	private:
		std::unordered_map<std::string, T> nameToAssetDataMap;
	};

	class assetsManagerType {
	public:
		/*
			1. Create all type of assets array
			2. Load all the assets using file manager and save it at respecive map
		*/
		void init();

		/*
			Get the assets type ID based the template type
			Template Type is assetsType
		*/
		template<typename T>
		const assetsIDType& getID() {
			for (std::unique_ptr<assetsBaseType>& assetsArray : assetsTypeArray) {
				if (assetsArray->getType() == typeid(T)) {
					return assetsArray->getID();
				}
			}
			throw("No Assets Type found");
		}

		/*
			Get the asset based on the assets type and name of the assets
			Template Type is assetsType
		*/
		template <typename T>
		T& getAsset(std::string key) {
			assetsIDType assetsID = this->getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				throw("Fail d_casting for asset");
			}
			else {
				return typedAsset->getData(key);
			}
		}

		/*
			call the function of individual asset type to add assets to the map
			Prevent the asset with the same type and same name to replace to old asset (To avoid potential memory leak)
			Template Type is assetsType
		*/
		template <typename T, typename... Args>
		void addAsset(std::string key, Args&&... args) {
			assetsIDType assetsID = getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for asset type");
			}
			else {
				if (!typedAsset->haveAsset(key)) {
					T assetItem{};
					loadAsset<T>(assetItem, std::forward<Args>(args)...);
					typedAsset->pushAsset(key, std::move(assetItem));
				}
			}
		}


		template<typename T>
		void addMetaData(T&, std::string) = delete;

		template<typename T>
		void getMetaData(T&, std::string) = delete;


		template<>
		void addMetaData<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName);

		template<>
		void getMetaData<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName);


		//template <typename T>
		//void addAsset(std::string key, std::string fileName1, std::string fileName2) {
		//	assetsIDType assetsID = getID<T>();
		//	std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//	assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
		//	if (typedAsset == nullptr) {
		//		throw("Fail d_casting for asset");
		//	}
		//	else {
		//		if (!typedAsset->haveAsset(key)) {
		//			T assetItem{};
		//			loadAsset<T>(assetItem, fileName1, fileName2);
		//			typedAsset->pushAsset(key, std::move(assetItem));
		//		}
		//	}
		//}

		/*
			for assets that create internally in the engine like mesh and shader
			call the function of individual asset type to add assets to the map
			Template Type is assetsType
		*/
		//template <typename T>
		//void addAsset(std::string key, T&& assets) {
		//	assetsIDType assetsID = getID<T>();
		//	std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//	assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
		//	if (typedAsset == nullptr) {
		//		throw("Fail d_casting for asset");
		//	}
		//	else {
		//		typedAsset->pushAsset(key, std::move(assets));
		//	}
		//}


		template <typename T>
		const std::unordered_map<std::string, T>& getAllAssets() {
			assetsIDType assetsID = getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());
			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for asset type");
			}
			else {
				return typedAsset->getAllAssets();
			}
		}

		template <typename T>
		std::unordered_map<std::string, T>& getAllEditableAssets() {
			assetsIDType assetsID = getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());

			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for asset type");
			}

			// Return a non-const reference to the asset map (modifiable access)
			return typedAsset->getAllEditableAssets();
		}
		/*
			Gets no. of loaded assets for the specified type.
			Get using assetsManager.getAssetCount<type>();
		*/
		template <typename T>
		int getAssetCount() {
			assetsIDType assetsID = getID<T>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<T>* typedAsset = dynamic_cast<assetsType<T>*>(asset.get());

			if (typedAsset == nullptr) {
				throw("Failed dynamic_cast for asset type");
			}
			else {
				return static_cast<int>(typedAsset->getAssetCount());
			}
		}

		template<typename T>
		void loadAllAssets();

		
		void deleteAllTextureAssets();
		void deleteAllFontAssets();

		void deleteAllAudioAssets();

		FMOD::System* getFMODSystem() const {
			return fmodSystem;
		}
		/*
			Unload all the assets
		*/
		void terminate();
	private:
		/*
			Helper fucntion to create the type of the assets data array during init stage
			Template Type is assetsType
		*/
		template<typename T>
		void createAssetsType() {
			std::unique_ptr<T> assetsPointer = std::make_unique<T>();
			std::size_t ID = this->assetsTypeArray.size();
			assetsPointer->setID(ID);
			this->assetsTypeArray.push_back(std::move(assetsPointer));
			return;
		}

		/*
			Default function when there is no load asset function for specific type of assets
		*/
		template<typename T>
		void loadAsset(T& asset, std::string fileName) {
			throw("No loadAsset Function for assets type");
		}

		template<typename T>
		void loadAsset(T& asset, std::string fileName1, std::string fileName2) {
			throw("No loadAsset Function for assets type");
		}

		template<typename T>
		void loadAsset(T& asset, std::string fileName, audioType::soundType type) {
			throw("No loadAsset Function for assets type");
		}

		template<typename T>
		void loadAsset(T& asset, std::string fileName, std::time_t lastModifiedTime) {
			throw("No loadAsset Function for assets type");
		}



	private:
		std::vector<std::unique_ptr<assetsBaseType>> assetsTypeArray;
		FMOD::System* fmodSystem = nullptr;

	};

	//Template type specialization for loadAsset
	template<>
	void assetsManagerType::loadAsset<textureType>(textureType& texture, std::string fileName);


	template<>
	void assetsManagerType::loadAsset<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName, std::time_t lastModifiedTime);

	//template specialization function to unload each type of asset
	template <typename T>
	void unloadAsset(T&);
	template<>
	void unloadAsset(audioType&);
	template<>
	void unloadAsset(textureType&);
	template<>
	void unloadAsset(spriteSheetType&);
	template<>
	void unloadAsset(fontType&);
	template<>
	void unloadAsset(meshType& mesh);
	template<>
	void unloadAsset(shaderType& shader);
}