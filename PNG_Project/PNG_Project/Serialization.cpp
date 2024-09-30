#include "Serialization.h"

#include "Component.h"

namespace png {
	namespace serialization {
		void serializeComponentData(const positionComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			/*rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value xValue;
			xValue.SetInt(data.x);
			component.AddMember("x", xValue, allocator);

			rapidjson::Value yValue;
			yValue.SetInt(data.y);
			component.AddMember("y", yValue, allocator);

			document.AddMember("test1TypeComponent", component, allocator);*/
			return;
		}
		void deserializeComponentData(positionComponentType& dataRef, rapidjson::Document& document) {
			/*if (!document.HasMember("test1TypeComponent") || !document["test1TypeComponent"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
			}
			const rapidjson::Value& component = document["test1TypeComponent"];

			if (!component.HasMember("x") || !component["x"].IsInt()) {
				std::cerr << "No member x" << "Function: " << __FUNCSIG__ << std::endl;
			}
			dataRef.x = component["x"].GetInt();

			if (!component.HasMember("y") || !component["y"].IsInt()) {
				std::cerr << "No member y" << "Function: " << __FUNCSIG__ << std::endl;
			}
			dataRef.y = component["y"].GetInt();*/

			return;
		}

		void serializeComponentData(const xformMatrixComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			/*rapidjson::Value component{ rapidjson::kObjectType };
			rapidjson::Value arrayValue{ rapidjson::kArrayType };

			for (std::size_t i{}; i < data.abc.size(); ++i) {
				arrayValue.PushBack(data.abc[i], allocator);
			}

			component.AddMember("abc", arrayValue, allocator);

			document.AddMember("test2TypeComponent", component, allocator);*/
			return;
		}
		void deserializeComponentData(xformMatrixComponentType& data, rapidjson::Document& document) {
			/*if (!document.HasMember("test2TypeComponent") || !document["test2TypeComponent"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
			}
			const rapidjson::Value& component = document["test2TypeComponent"];

			if (!component.HasMember("abc") || !component["abc"].IsArray()) {
				std::cerr << "No array abc. " << "Function: " << __FUNCSIG__ << std::endl;
			}
			const rapidjson::Value& arrayValue = component["abc"];
			for (rapidjson::SizeType i = 0; i < arrayValue.Size(); ++i) {
				if (!arrayValue[i].IsInt()) {
					std::cerr << "No integer value" << "Function: " << __FUNCSIG__ << std::endl;
					return;
				}
				data.abc.push_back(arrayValue[i].GetInt());
			}
			*/

			return;
		}

		void serializeComponentData(const volumeComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			return;
		}
		void deserializeComponentData(volumeComponentType& data, rapidjson::Document& document) {
			return;
		}
	}
}