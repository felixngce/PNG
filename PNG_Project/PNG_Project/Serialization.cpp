#include "Serialization.h"

#include "Component.h"

namespace png {
	namespace serialization {
		void serializeComponentData(const positionComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value xValue;
			xValue.SetFloat(data.pos.x);
			component.AddMember("x", xValue, allocator);

			rapidjson::Value yValue;
			yValue.SetFloat(data.pos.y);
			component.AddMember("y", yValue, allocator);

			document.AddMember("Position Component", component, allocator);
			return;
		}
		void deserializeComponentData(positionComponentType& dataRef, rapidjson::Document& document) {
			if (!document.HasMember("Position Component") || !document["Position Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = document["Position Component"];

			if (!component.HasMember("x") || !component["x"].IsFloat()) {
				std::cerr << "No member x" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.pos.x = component["x"].GetFloat();

			if (!component.HasMember("y") || !component["y"].IsFloat()) {
				std::cerr << "No member y" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.pos.y = component["y"].GetFloat();

			return;
		}

		void serializeComponentData(const xformMatrixComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value arraayValue{ rapidjson::kArrayType };

			for (std::size_t i{}; i < 3; ++i) {
				rapidjson::Value row(rapidjson::kArrayType);
				for (std::size_t j{}; j < 3; ++j) {
					row.PushBack(data.xformMatrix.m[i * 3 + j], allocator);
				}
				arraayValue.PushBack(row, allocator);
			}
			document.AddMember("Transform Matrix", arraayValue, allocator);

			return;
		}
		void deserializeComponentData(xformMatrixComponentType& data, rapidjson::Document& document) {
			if (!document.HasMember("Transform Matrix") || !document["Transform Matrix"].IsArray()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& matrix = document["Transform Matrix"];

			for (std::size_t i{}; i < 3; ++i) {
				const rapidjson::Value& row = matrix[static_cast<rapidjson::SizeType>(i)];
				if (!row.IsArray()) {
					std::cerr << "No Array" << "Function: " << __FUNCSIG__ << std::endl;
					return;
				}
				for (std::size_t j{}; j < 3; ++j) {
					data.xformMatrix.m2[i][j] = row[static_cast<rapidjson::SizeType>(j)].GetFloat();
					data.xformMatrix.m[i * 3 + j] = row[static_cast<rapidjson::SizeType>(j)].GetFloat();
				}
			}

			return;
		}

		void serializeComponentData(const colorComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value rValue;
			rValue.SetFloat(data.r);
			component.AddMember("r", rValue, allocator);

			rapidjson::Value gValue;
			gValue.SetFloat(data.g);
			component.AddMember("g", gValue, allocator);

			rapidjson::Value bValue;
			bValue.SetFloat(data.b);
			component.AddMember("b", bValue, allocator);

			rapidjson::Value aValue;
			aValue.SetFloat(data.a);
			component.AddMember("a", aValue, allocator);

			document.AddMember("Color Component", component, allocator);
			return;
		}
		void deserializeComponentData(colorComponentType& data, rapidjson::Document& document) {
			if (!document.HasMember("Color Component") || !document["Color Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = document["Color Component"];

			if (!component.HasMember("r") || !component["r"].IsFloat()) {
				std::cerr << "No member r" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			data.r = component["r"].GetFloat();

			if (!component.HasMember("g") || !component["g"].IsFloat()) {
				std::cerr << "No member g" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			data.g = component["g"].GetFloat();

			if (!component.HasMember("b") || !component["b"].IsFloat()) {
				std::cerr << "No member b" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			data.b = component["b"].GetFloat();

			if (!component.HasMember("a") || !component["a"].IsFloat()) {
				std::cerr << "No member a" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			data.a = component["a"].GetFloat();

			return;
		}

		void serializeComponentData(const velocityComponentType& data, rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value xValue;
			xValue.SetFloat(data.velocity.x);
			component.AddMember("x", xValue, allocator);

			rapidjson::Value yValue;
			yValue.SetFloat(data.velocity.y);
			component.AddMember("y", yValue, allocator);

			document.AddMember("Velocity Component", component, allocator);
			return;
		}
		void deserializeComponentData(velocityComponentType& dataRef, rapidjson::Document& document) {
			if (!document.HasMember("Velocity Component") || !document["Velocity Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = document["Velocity Component"];

			if (!component.HasMember("x") || !component["x"].IsFloat()) {
				std::cerr << "No member x" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.velocity.x = component["x"].GetFloat();

			if (!component.HasMember("y") || !component["y"].IsFloat()) {
				std::cerr << "No member y" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.velocity.y = component["y"].GetFloat();

			return;
		}
	}
}