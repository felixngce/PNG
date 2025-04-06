/*!************************************************************************
\file   Serialization.h
\author Yuen Harriman, 2301447, Harriman.yuen@digipen.edu

\date	26 Oct 2024

\brief
	This file contains declaration of functions responsible for serializing and deserializing
	component data in the game engine using the RapidJSON library. It handles
	the serialization of various component types such as position, transformation,
	color, and velocity into JSON format and deserializes them back into component
	structures. The serialization helps in saving and loading entity component data.
************************************************************************/
#pragma once

#include <rapidjson/writer.h>
#include <rapidjson/document.h>
#include <string>
namespace png {
	//Forward Declaration
	struct positionComponentType;
	struct xformComponentType;
	struct colorComponentType;
	struct velocityComponentType;
	struct xformMatrixComponentType;
	struct textureComponentType;
	struct spriteSheetComponentType;
	struct boxCollider2DComponentType;
	struct scriptComponentType;
	struct audioComponentType;
	struct nameComponentType;
	struct animatorComponentType;
	struct textComponentType;

	// Assets Forward Declaration
	struct parameterControllerType;
	struct conditionsControllerType;
	struct transitionControllerType;
	struct stateControllerType;
	struct controllerAssetType;
	struct spriteSheetType;
	struct animationClipAssetType;
	struct clipEventsType;
	struct clipSpriteType;

	namespace serialization {

		//Return a string representation of the value
		template<typename T>
		std::string deserializeValue(rapidjson::Value& value);

		void serializeComponentData(const positionComponentType&, rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(positionComponentType&, rapidjson::Value&);

		void serializeComponentData(const xformComponentType&, rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(xformComponentType&, rapidjson::Value&);

		void serializeComponentData(const colorComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(colorComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const velocityComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(velocityComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const xformMatrixComponentType&, rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(xformMatrixComponentType&, rapidjson::Value&);

		void serializeComponentData(const textureComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(textureComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const spriteSheetComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(spriteSheetComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const boxCollider2DComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(boxCollider2DComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const scriptComponentType& data, rapidjson::Value& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(scriptComponentType& data, rapidjson::Value& document);

		void serializeComponentData(const audioComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(audioComponentType& dataRef, rapidjson::Value& entityObject);

		void serializeComponentData(const nameComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(nameComponentType& dataRef, rapidjson::Value& entityObject);

		void serializeComponentData(const textComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(textComponentType& dataRef, rapidjson::Value& entityObject);

		void serializeComponentData(const animatorComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(animatorComponentType& dataRef, rapidjson::Value& entityObject);


		// Assets Serialization
		void serializeAssetData(const spriteSheetType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(spriteSheetType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const controllerAssetType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(controllerAssetType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const parameterControllerType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(parameterControllerType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const conditionsControllerType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(conditionsControllerType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const transitionControllerType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(transitionControllerType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const stateControllerType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(stateControllerType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const animationClipAssetType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(animationClipAssetType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const clipEventsType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(clipEventsType& data, rapidjson::Value& entityObject);

		void serializeAssetData(const clipSpriteType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeAssetData(clipSpriteType& data, rapidjson::Value& entityObject);

	}
}