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

\The functions consist of:
	- serializeComponentData(const positionComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator&): Serializes position component data to JSON.
	- deserializeComponentData(positionComponentType&, rapidjson::Document&): Deserializes position component data from JSON.
	- serializeComponentData(const xformComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator&): Serializes transformation component data to JSON.
	- deserializeComponentData(xformComponentType&, rapidjson::Document&): Deserializes transformation component data from JSON.
	- serializeComponentData(const colorComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator&): Serializes color component data to JSON.
	- deserializeComponentData(colorComponentType&, rapidjson::Document&): Deserializes color component data from JSON.
	- serializeComponentData(const velocityComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator&): Serializes velocity component data to JSON.
	- deserializeComponentData(velocityComponentType&, rapidjson::Document&): Deserializes velocity component data from JSON.
************************************************************************/
#pragma once

#include <rapidjson/writer.h>
#include <rapidjson/document.h>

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


	namespace serialization {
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
	}
}