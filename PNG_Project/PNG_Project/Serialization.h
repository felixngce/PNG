#pragma once

#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include <rapidjson/document.h>

namespace png {
	//Forward Declaration
	struct test1Type;
	struct test2Type;
	namespace serialization {
		void serializeComponentData(const test1Type&, rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(test1Type&, rapidjson::Document&);

		void serializeComponentData(const test2Type&, rapidjson::Document&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&);
		void deserializeComponentData(test2Type&, rapidjson::Document&);
	}
}