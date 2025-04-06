/* Start Header
*****************************************************************/
/*!
\file ScriptConnector.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Nov 21, 2024
\brief This contains implementation of the script Connector and the internal call function.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#pragma once

#include <mono/metadata/assembly.h>
#include <mono/jit/jit.h>
#include <functional>

#include "Factory.h"
#include "Assets.h"
#include "SceneManager.h"

namespace png {
	//Mono Component Type
	//A intermidiate component type to convert between mono type to c++ type
	struct monoTextureComponentType {
		MonoString* textureName;
	};

	struct monoTextComponentType {
		MonoString* text;
	};

	struct monoAnimatorComponentType {
		MonoString* controller;
		bool toPlay;
	};

	struct monoSpriteSheetComponentType {
		MonoString* spriteSheetName;
		int spriteSheetID;
		bool hasEnded;
	};

	/*
		Script Connector connects c# function back to c++. It allows C# mono environment to use and reference function in the game engine
	*/
	class scriptConnectorType {
	public:
		static scriptConnectorType& getInstance() { static scriptConnectorType instance; return instance; }
		/*
		\brief
			initialize the component factory reference.
			Adding the internal call function and component from c#
		\param factoryRf
			reference to the component Factory
		*/
		void init(factoryType& factoryRf, assetsManagerType& assetsManagerRf, sceneManagerType& sceneManagerRf, audioSystemType& audioSystem);
		/*
		\brief 
			Call the removeEntity function in componentFactory
		\param entityID
			entityType, Id of entity
		*/
		void removeEntity(entityType entityID);

		/*
		\brief
			Get the data of the selected entity of the type
			template type is the component Type
		\param entityID
			entity ID
		return 
			const reference of the data
		*/
		template<typename T>
		const T& getData(entityType entityID) {
			return componentFactory->getComponentData<T>(entityID);
		}
		/*
		\brief
			Get the asset data of the given assetName
			template type is the asset Type
		\param assetName
			Asset Name used as key to get the data
		return
			const reference of the data
		*/
		template<typename T>
		const T& getAssetData(const std::string& assetName) {
			return assetsManager->getAsset<T>(assetName);
		}
		/*
		\brief
			SEt the data of the selected entity of the type
			template type is the component Type
		\param entityID
			entity ID
		\param data
			r value reference of the data
		return
			NIL
		*/
		template <typename T>
		void setData(entityType entityID, T&& data) {
			componentFactory->setComponent<T>(entityID, data);
		}



		template<typename T>
		void removeComponent(entityType entityID) {
			componentFactory->removeComponent<T>(entityID);
		}


		/*
		\brief
			check whether the entity has the corresponding component in Mono
		\param monoType
			component Type in mono
		\param entityID
			entity ID
		return
			true if mono component exist
		*/
		bool hasMonoComponent(MonoType* monoType, entityType entityID);

		/*
		\brief
			Load Prefab into active entity
		\param prefabName
			the name of the prefab
		\return
			entity ID of the entity created from the prefab
		*/
		entityType loadPrefab(std::string prefabName);

		/*
		\brief
			Get the current scene from the scene manager
		\return
			std::string, scene name
		*/
		std::string getCurrentScene();
		/*
		\brief
			initiate the process of scene transition
		\param scene
			std::string, next scene name
		*/
		void transitionScene(std::string scene);

		/*
		\brief
			Play the BGM from the start
		\param audioName
			std::string, BGM name (without extension)
		*/
		void playBGM(std::string audioName);
		/*
		\brief
			Stop all BGM
		*/
		void stopBGM(std::string audioName);
		/*
		\brief
			Play the BGM from where it left off
		*/
		void unpauseBGM(std::string audioName);
		/*
		\brief
			Play the SFX
		\param audioName
			std::string, SFX name (without extension)
		*/
		void playSFX(std::string audioName);
		/*
		\brief
			set the BGM volume
		\param audioName
			std::string, BGM name (without extension)
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
		void setBGMVol(std::string, double volume);
		/*
		\brief
			get the BGM volume
		\return 
			double, volume (range from 0 smallest to 1 largest)
		*/
		double getBGMVol();
		/*
		\brief
			set the SFX volume
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
		void setSFXVol(double volume);
		/*
		\brief
			get the SFX volume
		\return
			double, volume (range from 0 smallest to 1 largest)
		*/
		double getSFXVol();
		/*
		\brief
			set the Master volume
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
		void setMasterVol(double volume);
		/*
		\brief
			get the Master volume
		\return
			double, volume (range from 0 smallest to 1 largest)
		*/
		double getMasterVol();
	protected:
		/*
		\brief
			Check whether the entity has the component in this game engine
		\param entityID
			entity ID
		\bool
			true if component exist
		*/
		template <typename T>
		bool hasComponent(entityType entityID) {
			return componentFactory->hasComponent<T>(entityID);
		}
	private:
		/*
		\brief
			Helper function that connect the internal call function into c#
		*/
		void addFunction();
		/*
		\brief
			Helper function that get the component Type from the c# environment and added into the map of c#, c++ component map
		*/
		void addComponents();
	private:
		factoryType* componentFactory;
		assetsManagerType* assetsManager;
		sceneManagerType* sceneManager;
		audioSystemType* audioSystem;
		std::unordered_map<MonoType*, std::function<bool(entityType)>> entityHasMonoComponent;
	private:
		scriptConnectorType() : componentFactory{}, assetsManager{}, sceneManager{}, audioSystem{}, entityHasMonoComponent {} {};
	};

	/*/
		Interncall Section: Internal Call Function is directly matching the internal call function in c# so that mono can 
		connect both function and c# able to call c++ function. This is where the mono type convert to c++ type
	*/
	namespace scriptFunction {
		namespace internalCall {
			//Entity
			bool entityHasComponent(entityType entityID, MonoReflectionType* componentType);
			entityType getReferencedEntity(entityType entityID, int index);
			std::size_t getReferencedEntitySize(entityType entityID);
			entityType loadPrefab(MonoString* prefabName);
			void removeEntity(entityType entityID);

			//Input
			void getSceneMousePosition(Vector2DType* posPtr);
			bool isMousePressed(int button);
			bool isMouseReleased(int button);
			void mouseScroll(double* xOffset, double* yOffset);
			void resetMouseScroll();
			bool isKeyDown(int button);
			bool isKeyReleased(int button);
			bool isKeyPressed(int button);

			//Assets
			void getTextureSize(entityType entityID, Vector2DType* sizePtr);

			//Component

			void deleteAnimatorComponent(entityType entityID);
			void deleteSpriteSheetComponent(entityType entityID);

			void animatorComponentGetData(entityType entityID, monoAnimatorComponentType* animator);
			void animatorComponentSetData(entityType entityID, monoAnimatorComponentType* animator);

			void spriteSheetComponentGetData(entityType entityID, monoSpriteSheetComponentType* spriteSheet);
			void spriteSheetComponentSetData(entityType entityID, monoSpriteSheetComponentType* spriteSheet);

			void positionComponenSetData(entityType entityID, positionComponentType* position);
			void positionComponentGetData(entityType entityID, positionComponentType* position);

			void xformComponentGetData(entityType entityID, xformComponentType* position);
			void xformComponentSetData(entityType entityID, xformComponentType* position);

			void colorComponentGetData(entityType entityID, colorComponentType* color);
			void colorComponentSetData(entityType entityID, colorComponentType* color);

			void velocityComponentGetData(entityType entityID, velocityComponentType* velocity);
			void velocityComponentSetData(entityType entityID, velocityComponentType* velocity);

			void audioComponentGetData(entityType entityID, audioComponentType* velocity);
			void audioComponentSetData(entityType entityID, audioComponentType* velocity);

			void textureComponentGetData(entityType entityID, monoTextureComponentType* texture);
			void textureComponentSetData(entityType entityID, monoTextureComponentType* texture);

			void textComponentGetData(entityType entityID, monoTextComponentType* text);
			void textComponentSetData(entityType entityID, monoTextComponentType* text);

			//Scene
			MonoString* getCurrentScene();
			void loadScene(MonoString* scene);

			//Game
			void quitGame();

			//Audio
			void playBGM(MonoString* audioName);
			void stopBGM(MonoString* audioName);
			void unpauseBGM(MonoString* audioName);
			void playSFX(MonoString* audioName);
			void setBGMVol(MonoString* audioName, double volume);
			double getBGMVol();
			void setSFXVol(double volume);
			double getSFXVol();
			void setMasterVol(double volume);
			double getMasterVol();

			//Camera
			void getCamPosition(float* x, float* y);
			void setCamPosition(float x, float y);

			//Debug
			void errorThrow(MonoString* message);
		}
	}

}