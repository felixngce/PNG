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
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value scale{ rapidjson::kObjectType };
			rapidjson::Value xValue;
			xValue.SetFloat(data.scale.x);
			scale.AddMember("x", xValue, allocator);
			rapidjson::Value yValue;
			yValue.SetFloat(data.scale.y);
			scale.AddMember("y", yValue, allocator);
			component.AddMember("Scale", scale, allocator);

			rapidjson::Value trans{ rapidjson::kObjectType };
			xValue.SetFloat(data.translation.x);
			trans.AddMember("x", xValue, allocator);
			yValue.SetFloat(data.translation.y);
			trans.AddMember("y", yValue, allocator);
			component.AddMember("Translation", trans, allocator);

			rapidjson::Value rot;
			rot.SetFloat(data.rotation);
			component.AddMember("Rotation", rot, allocator);


			document.AddMember("Transform Matrix", component, allocator);

			return;
		}
		void deserializeComponentData(xformMatrixComponentType& data, rapidjson::Document& document) {
			if (!document.HasMember("Transform Matrix") || !document["Transform Matrix"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = document["Transform Matrix"];

			if (component.HasMember("Scale")) {
				const rapidjson::Value& scale = component["Scale"];
				if (scale.HasMember("x")) {
					data.scale.x = scale["x"].GetFloat();
				}
				if (scale.HasMember("y")) {
					data.scale.y = scale["y"].GetFloat();
				}
			}

			if (component.HasMember("Translation")) {
				const rapidjson::Value& trans = component["Translation"];
				if (trans.HasMember("x")) {
					data.translation.x = trans["x"].GetFloat();
				}
				if (trans.HasMember("y")) {
					data.translation.y = trans["y"].GetFloat();
				}
			}

			if (component.HasMember("Rotation")) {
				data.rotation = component["Rotation"].GetFloat();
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