/*!************************************************************************
\file   Serialization.cpp
\author Yuen Harriman, 2301447, Harriman.yuen@digipen.edu

\date	26 Oct 2024

\brief
	This file contains functions responsible for serializing and deserializing
	component data in the game engine using the RapidJSON library. It handles
	the serialization of various component types such as position, transformation,
	color, and velocity into JSON format and deserializes them back into component
	structures. The serialization helps in saving and loading entity component data.
************************************************************************/
#include "Serialization.h"

#include "Component.h"

namespace png {
	namespace serialization {
		void serializeComponentData(const positionComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value xValue;
			xValue.SetFloat(data.pos.x);
			component.AddMember("x", xValue, allocator);

			rapidjson::Value yValue;
			yValue.SetFloat(data.pos.y);
			component.AddMember("y", yValue, allocator);

			rapidjson::Value zValue;
			zValue.SetUint64(data.layer);
			component.AddMember("z", zValue, allocator);
			entityObject.AddMember("Position Component", component, allocator);
			return;
		}
		void deserializeComponentData(positionComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Position Component") || !entityObject["Position Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Position Component"];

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

			if (!component.HasMember("z") || !component["z"].IsUint64()) {
				std::cerr << "No member z" << "Function " << __FUNCSIG__ << std::endl;
			}

			dataRef.layer = component["z"].GetUint64();
			return;
		}

		void serializeComponentData(const xformComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value scale{ rapidjson::kObjectType };
			rapidjson::Value xValue;
			xValue.SetFloat(data.scale.x);
			scale.AddMember("x", xValue, allocator);
			rapidjson::Value yValue;
			yValue.SetFloat(data.scale.y);
			scale.AddMember("y", yValue, allocator);
			component.AddMember("Scale", scale, allocator);

			rapidjson::Value rot;
			rot.SetFloat(data.rotation);
			component.AddMember("Rotation", rot, allocator);


			entityObject.AddMember("Transform Matrix", component, allocator);

			return;
		}
		void deserializeComponentData(xformComponentType& data, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Transform Matrix") || !entityObject["Transform Matrix"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Transform Matrix"];

			if (component.HasMember("Scale")) {
				const rapidjson::Value& scale = component["Scale"];
				if (scale.HasMember("x")) {
					data.scale.x = scale["x"].GetFloat();
				}
				if (scale.HasMember("y")) {
					data.scale.y = scale["y"].GetFloat();
				}
			}

			if (component.HasMember("Rotation")) {
				data.rotation = component["Rotation"].GetFloat();
			}

			return;
		}

		void serializeComponentData(const colorComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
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

			entityObject.AddMember("Color Component", component, allocator);
			return;
		}
		void deserializeComponentData(colorComponentType& data, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Color Component") || !entityObject["Color Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Color Component"];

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

		void serializeComponentData(const velocityComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value xValue;
			xValue.SetFloat(data.velocity.x);
			component.AddMember("x", xValue, allocator);

			rapidjson::Value yValue;
			yValue.SetFloat(data.velocity.y);
			component.AddMember("y", yValue, allocator);

			entityObject.AddMember("Velocity Component", component, allocator);


			return;
		}
		void deserializeComponentData(velocityComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Velocity Component") || !entityObject["Velocity Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Velocity Component"];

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

		void serializeComponentData(const xformMatrixComponentType&, rapidjson::Value&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&) {}
		void deserializeComponentData(xformMatrixComponentType&, rapidjson::Value&) {}

		void serializeComponentData(const boxCollider2DComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value grid;
			grid.SetBool(data.isGrid);
			component.AddMember("isGrid", grid, allocator);

			rapidjson::Value width;
			width.SetFloat(data.width);
			component.AddMember("Width", width, allocator);

			rapidjson::Value height;
			height.SetFloat(data.height);
			component.AddMember("Height", height, allocator);

			entityObject.AddMember("Box Collider Component", component, allocator);


			return;
		}
		void deserializeComponentData(boxCollider2DComponentType& dataRef, rapidjson::Value& entityObject) {

			if (!entityObject.HasMember("Box Collider Component") || !entityObject["Box Collider Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Box Collider Component"];

			if (!component.HasMember("Width") || !component["Width"].IsFloat()) {
				std::cerr << "No member x" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.width = component["Width"].GetFloat();

			if (!component.HasMember("Height") || !component["Height"].IsFloat()) {
				std::cerr << "No member y" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.height = component["Height"].GetFloat();


			if (!component.HasMember("isGrid") || !component["isGrid"].IsBool()) {
				std::cerr << "No member y" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.isGrid = component["isGrid"].GetBool();

			return;
		}

		void serializeComponentData(const textureComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.textureName.c_str(), data.textureName.size()));
			component.AddMember("texture Name", value, allocator);

			entityObject.AddMember("Texture Component", component, allocator);
		}
		void deserializeComponentData(textureComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Texture Component") || !entityObject["Texture Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Texture Component"];

			if (!component.HasMember("texture Name") || !component["texture Name"].IsString()) {
				std::cerr << "No member texture Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.textureName = component["texture Name"].GetString();
		}

		void serializeComponentData(const spriteSheetComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };


			rapidjson::Value rowsValue;
			rowsValue.SetUint64(data.rows);
			component.AddMember("Rows", rowsValue, allocator);

			rapidjson::Value columnsValue;
			columnsValue.SetUint64(data.columns);
			component.AddMember("Columns", columnsValue, allocator);

			rapidjson::Value animationSpeedValue;
			animationSpeedValue.SetFloat(data.animationSpeed);
			component.AddMember("animationSpeed", animationSpeedValue, allocator);
		
			entityObject.AddMember("SpriteSheet Component", component, allocator);
		}

		void deserializeComponentData(spriteSheetComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("SpriteSheet Component") || !entityObject["SpriteSheet Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["SpriteSheet Component"];

			if (!component.HasMember("Rows") || !component["Rows"].IsUint64()) {
				std::cerr << "No SpriteSheet Rows " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.rows = component["Rows"].GetUint64();

			if (!component.HasMember("Columns") || !component["Columns"].IsUint64()) {
				std::cerr << "No SpriteSheet Columns " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.columns = component["Columns"].GetUint64();

			if (!component.HasMember("animationSpeed") || !component["animationSpeed"].IsFloat()) {
				std::cerr << "No SpriteSheet animationSpeed " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.animationSpeed = component["animationSpeed"].GetFloat();
		}

		void serializeComponentData(const scriptComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.scriptName.c_str(), data.scriptName.size()));
			component.AddMember("Script Name", value, allocator);

			rapidjson::Value referencedArray{ rapidjson::kArrayType };
			for (const auto& entity : data.referencedEntity) {
				rapidjson::Value entityValue;
				entityValue.SetUint64(entity);
				referencedArray.PushBack(entityValue, allocator);
			}
			component.AddMember("Referenced Entities", referencedArray, allocator);

			entityObject.AddMember("Script Component", component, allocator);
		}
		void deserializeComponentData(scriptComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Script Component") || !entityObject["Script Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Script Component"];

			if (!component.HasMember("Script Name") || !component["Script Name"].IsString()) {
				std::cerr << "No member Script Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.scriptName = component["Script Name"].GetString();

			if (!component.HasMember("Referenced Entities") || !component["Referenced Entities"].IsArray()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& array = component["Referenced Entities"].GetArray();

			dataRef.referencedEntity.clear();
			for (rapidjson::SizeType i{}; i < array.Size(); i++) {
				dataRef.referencedEntity.emplace_back(array[i].GetUint64());
			}
		}
		
		void serializeComponentData(const audioComponentType & data, rapidjson::Value & entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.audioName.c_str(), data.audioName.size()));
			component.AddMember("audio Name", value, allocator);

			entityObject.AddMember("Audio Component", component, allocator);
		}
		void deserializeComponentData(audioComponentType& dataRef, rapidjson::Value & entityObject) {
			if (!entityObject.HasMember("Audio Component") || !entityObject["Audio Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Audio Component"];

			if (!component.HasMember("audio Name") || !component["audio Name"].IsString()) {
				std::cerr << "No member audio Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.audioName = component["audio Name"].GetString();
		}

		void serializeComponentData(const nameComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.name.c_str(), data.name.size()));
			component.AddMember("Entity Name", value, allocator);

			entityObject.AddMember("Name Component", component, allocator);
		}
		void deserializeComponentData(nameComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Name Component") || !entityObject["Name Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Name Component"];

			if (!component.HasMember("Entity Name") || !component["Entity Name"].IsString()) {
				std::cerr << "No member Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.name = component["Entity Name"].GetString();
		}
		void serializeComponentData(const textComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.text.c_str(), data.text.size()));
			component.AddMember("Text", value, allocator);

			entityObject.AddMember("Text Component", component, allocator);
		}
		void deserializeComponentData(textComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Text Component") || !entityObject["Text Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Text Component"];

			if (!component.HasMember("Text") || !component["Text"].IsString()) {
				std::cerr << "No member texture Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.text = component["Text"].GetString();
		}
	}
}