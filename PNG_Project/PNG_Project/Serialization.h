#pragma once

#include <rapidjson/writer.h>
#include <rapidjson/document.h>

namespace png {
	//Forward Declaration
	struct positionComponentType;
	struct xformMatrixComponentType;
	struct colorComponentType;
	struct velocityComponentType;

	namespace serialization {
		void serializeComponentData(const positionComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(positionComponentType&, rapidjson::Document&);

		void serializeComponentData(const xformMatrixComponentType&, rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(xformMatrixComponentType&, rapidjson::Document&);

		void serializeComponentData(const colorComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(colorComponentType& data, rapidjson::Document& document);

		void serializeComponentData(const velocityComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator);
		void deserializeComponentData(velocityComponentType& data, rapidjson::Document& document);
	}
}