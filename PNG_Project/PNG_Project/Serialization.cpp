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
#include "Controller.h"
#include "AnimationClip.h"
#include "Assets.h"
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
				std::cerr << "No member width" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.width = component["Width"].GetFloat();

			if (!component.HasMember("Height") || !component["Height"].IsFloat()) {
				std::cerr << "No member height" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.height = component["Height"].GetFloat();


			if (!component.HasMember("isGrid") || !component["isGrid"].IsBool()) {
				std::cerr << "No member isGrid" << "Function: " << __FUNCSIG__ << std::endl;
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

			rapidjson::Value jsonName;
			jsonName.SetString(rapidjson::StringRef(data.spriteSheetName.c_str(), data.spriteSheetName.size()));
			component.AddMember("spriteSheetName", jsonName, allocator);


			rapidjson::Value rowsValue;
			rowsValue.SetUint64(data.spriteSheetID);
			component.AddMember("spriteSheetID", rowsValue, allocator);

		
			entityObject.AddMember("SpriteSheet Component", component, allocator);
		}

		void deserializeComponentData(spriteSheetComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("SpriteSheet Component") || !entityObject["SpriteSheet Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["SpriteSheet Component"];

			if (!component.HasMember("spriteSheetName") || !component["spriteSheetName"].IsString()) {
				std::cerr << "No SpriteSheet Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			if (!component.HasMember("spriteSheetID") || !component["spriteSheetID"].IsUint64()) {
				std::cerr << "No SpriteSheet ID " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.spriteSheetID = component["spriteSheetID"].GetUint64();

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

		void serializeComponentData(const animatorComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.controller.c_str(), data.controller.size()));
			component.AddMember("Controller Name", value, allocator);


			rapidjson::Value value2;
			value2.SetBool(data.toPlay);
			component.AddMember("To Play", value2, allocator);

			entityObject.AddMember("Controller Component", component, allocator);


		}

		void deserializeComponentData(animatorComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Controller Component") || !entityObject["Controller Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Controller Component"];

			if (!component.HasMember("Controller Name") || !component["Controller Name"].IsString()) {
				std::cerr << "No Contoller Name " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			if (!component.HasMember("To Play") || !component["To Play"].IsBool()) {
				std::cerr << "No member To Play " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.toPlay = component["To Play"].GetBool();

			dataRef.controller = component["Controller Name"].GetString();
		}
		void serializeComponentData(const textComponentType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.text.c_str(), data.text.size()));
			component.AddMember("Text", value, allocator);

			
			rapidjson::Value value2;
			value2.SetString(rapidjson::StringRef(data.ttf.c_str(), data.ttf.size()));
			component.AddMember("Font Type", value2, allocator);
			
			entityObject.AddMember("Text Component", component, allocator);

		}
		void deserializeComponentData(textComponentType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("Text Component") || !entityObject["Text Component"].IsObject()) {
				std::cerr << "No Component Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& component = entityObject["Text Component"];

			if (!component.HasMember("Text") || !component["Text"].IsString()) {
				std::cerr << "No member Text " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.text = component["Text"].GetString();
			if (!component.HasMember("Font Type") || !component["Font Type"].IsString()) {
				std::cerr << "No member Font Type " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.ttf = component["Font Type"].GetString();
		}

		template <typename T>
		std::string deserializeValue(rapidjson::Value& value) {
			// Check if the field is a float
			if (value.IsFloat()) {
				float floatValue = value.GetFloat();
				return std::to_string(floatValue);
			}
			else if (value.IsDouble()) {
				double doubleValue = value.GetDouble();
				return std::to_string(doubleValue);
			}
			// Check if the field is a string
			else if (value.IsString()) {
				return value.GetString();
			}
			// Check if the field is a boolean
			else if (value.IsBool()) {
				return std::to_string(value.GetBool());
			} 
			else {
				std::cerr << "Unsupported type" << std::endl;
				return "";
			}
		}


		// serialization functions for assets
		void serializeAssetData(const controllerAssetType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value asset{ rapidjson::kObjectType };

			rapidjson::Value controllerName;
			controllerName.SetString(rapidjson::StringRef(data.controllerName.c_str(), data.controllerName.size()));
			assetObject.AddMember("controller name", controllerName, allocator);

			rapidjson::Value entryState;
			entryState.SetString(rapidjson::StringRef(data.entryState.c_str(), data.entryState.size()));
			assetObject.AddMember("entryState", entryState, allocator);

		}




		void deserializeAssetData(controllerAssetType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("controller name") || !entityObject["controller name"].IsString()) {
				std::cerr << "No Controller Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			} 
			dataRef.controllerName = entityObject["controller name"].GetString();

			if (!entityObject.HasMember("entryState") || !entityObject["entryState"].IsString()) {
				std::cerr << "No Entry State " << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.entryState = entityObject["entryState"].GetString();



			//dataRef.controller = component["Controller Name"].GetString();
		}


		//Deserializing each section of Animation Controller


		void serializeAssetData(const parameterControllerType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value parameter{ rapidjson::kObjectType };

			rapidjson::Value name;
			name.SetString(rapidjson::StringRef(data.name.c_str(), data.name.size()));
			assetObject.AddMember("name", name, allocator);

			rapidjson::Value type;
			type.SetString(rapidjson::StringRef(data.type.c_str(), data.type.size()));
			assetObject.AddMember("type", type, allocator);

			rapidjson::Value defaultValue;
			defaultValue.SetString(rapidjson::StringRef(data.defaultValue.c_str(), data.defaultValue.size()));
			assetObject.AddMember("defaultValue", defaultValue, allocator);

		}

		void deserializeAssetData(parameterControllerType& dataRef,rapidjson::Value& paramObj) {
			

			if (!paramObj.HasMember("name") || !paramObj["name"].IsString()) {
				std::cerr << "No Parameter Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.name = paramObj["name"].GetString();

			if (!paramObj.HasMember("type") || !paramObj["name"].IsString()) {
				std::cerr << "No Parameter Type" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.type = paramObj["type"].GetString();

			if (!paramObj.HasMember("defaultValue")) {
				std::cerr << "No Parameter Default Value" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.defaultValue = deserializeValue<std::string>(paramObj["defaultValue"]);

			


		}

		void serializeAssetData(const conditionsControllerType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value condition{ rapidjson::kObjectType };

			rapidjson::Value parameter;
			parameter.SetString(rapidjson::StringRef(data.parameter.c_str(), data.parameter.size()));
			condition.AddMember("parameter", parameter, allocator);

			rapidjson::Value comparison;
			comparison.SetString(rapidjson::StringRef(data.comparison.c_str(), data.comparison.size()));
			condition.AddMember("comparison", comparison, allocator);

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.value.c_str(), data.value.size()));
			condition.AddMember("value", value, allocator);

			assetObject.AddMember("Condition", condition, allocator);

		}


		void deserializeAssetData(conditionsControllerType& dataRef, rapidjson::Value& conditionObj) {
			if (!conditionObj.HasMember("parameter") || !conditionObj["parameter"].IsString()) {
				std::cerr << "No Parameter" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.parameter = conditionObj["parameter"].GetString();

			if (!conditionObj.HasMember("comparison") || !conditionObj["comparison"].IsString()) {
				std::cerr << "No Comparison Object" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.comparison = conditionObj["comparison"].GetString();

			if (!conditionObj.HasMember("value")) {
				std::cerr << "No Condition Value" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.value = deserializeValue<std::string>(conditionObj["value"]);


		}

		void serializeAssetData(const transitionControllerType& data, rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value toState;
			toState.SetString(rapidjson::StringRef(data.toState.c_str(), data.toState.size()));
			entityObject.AddMember("toState", toState, allocator);


			rapidjson::Value exitTime;
			exitTime.SetFloat(roundf(data.exitTime * 10.f) / 10.f);
			std::cout << "Exit Time" << (data.exitTime * 10.f) / 10.f << std::endl;
			entityObject.AddMember("exitTime", exitTime, allocator);

			rapidjson::Value transitionDuration;
			transitionDuration.SetFloat(roundf(data.transitionDuration * 10.f) / 10.f);
			std::cout << "Transition Duration" << (data.transitionDuration * 10.f) / 10.f << std::endl;
			entityObject.AddMember("transitionDuration", transitionDuration, allocator);

		}


		void deserializeAssetData(transitionControllerType& dataRef, rapidjson::Value& transitionObj) {
			if (!transitionObj.HasMember("toState") || !transitionObj["toState"].IsString()) {
				std::cerr << "No To State" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.toState = transitionObj["toState"].GetString();

			if (!transitionObj.HasMember("exitTime") || !transitionObj["exitTime"].IsFloat()) {
				std::cerr << "No Exit Time" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.exitTime = transitionObj["exitTime"].GetFloat();

			if (!transitionObj.HasMember("transitionDuration") || !transitionObj["transitionDuration"].IsFloat()) {
				std::cerr << "No Transition Duration" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.transitionDuration = transitionObj["transitionDuration"].GetFloat();

		}

		void deserializeAssetData(stateControllerType& dataRef,rapidjson::Value& stateObj) {
			if (!stateObj.HasMember("name") || !stateObj["name"].IsString()) {
				std::cerr << "No State Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.name = stateObj["name"].GetString();

			if (!stateObj.HasMember("animationClip") || !stateObj["animationClip"].IsString()) {
				std::cerr << "No Animation Clip" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.animationClip = stateObj["animationClip"].GetString();

			if (!stateObj.HasMember("loop") || !stateObj["loop"].IsNumber()) {
				std::cerr << "No Loop" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			if (!stateObj.HasMember("position") || !stateObj["position"].IsObject()) {
				std::cerr << "No State Position" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			const rapidjson::Value& position = stateObj["position"];


			if (!position.HasMember("x") || !position["x"].IsNumber()) {
				std::cerr << "No x value in position" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.position.x = position["x"].GetFloat(); 

			if (!position.HasMember("y") || !position["y"].IsNumber()) {
				std::cerr << "No y value in position" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.position.y = position["y"].GetFloat();  



			dataRef.loop = stateObj["loop"].GetUint64();

		}

		void serializeAssetData(const stateControllerType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value name;
			name.SetString(rapidjson::StringRef(data.name.c_str(), data.name.size()));
			std::cout << "State Name" << data.name << std::endl;
			assetObject.AddMember("name", name, allocator);

			rapidjson::Value animationClip;
			animationClip.SetString(rapidjson::StringRef(data.animationClip.c_str(), data.animationClip.size()));
			assetObject.AddMember("animationClip", animationClip, allocator);

			rapidjson::Value loop;
			loop.SetUint64(data.loop);
			assetObject.AddMember("loop", loop, allocator);

			rapidjson::Value positionValue(rapidjson::kObjectType);
			rapidjson::Value xVal;
			xVal.SetFloat(data.position.x);
			positionValue.AddMember("x", xVal, allocator);


			rapidjson::Value yVal;
			yVal.SetFloat(data.position.y);
			positionValue.AddMember("y", yVal, allocator);

			assetObject.AddMember("position", positionValue, allocator);

		}

		void serializeAssetData(const spriteSheetType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value value;
			value.SetString(rapidjson::StringRef(data.spriteSheetName.c_str(), data.spriteSheetName.size()));
			assetObject.AddMember("spriteSheetName", value, allocator);

			rapidjson::Value rowsValue;
			rowsValue.SetUint64(data.rows);
			assetObject.AddMember("rows", rowsValue, allocator);

			rapidjson::Value columnsValue;
			columnsValue.SetUint64(data.columns);
			assetObject.AddMember("columns", columnsValue, allocator);

			rapidjson::Value lastSlicedValue;
			lastSlicedValue.SetInt64(data.lastModifiedTime);
			assetObject.AddMember("lastSliced", lastSlicedValue, allocator);

			//entityObject.AddMember("SpriteSheet Component", component, allocator);
		}

		void deserializeAssetData(spriteSheetType& dataRef, rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("spriteSheetName") || !entityObject["spriteSheetName"].IsString()) {
				std::cerr << "No SpriteSheet Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.spriteSheetName = entityObject["spriteSheetName"].GetString();

			if (!entityObject.HasMember("rows") || !entityObject["rows"].IsInt()) {
				std::cerr << "No Rows" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.rows = entityObject["rows"].GetInt();

			if (!entityObject.HasMember("columns") || !entityObject["columns"].IsInt()) {
				std::cerr << "No Columns" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.columns = entityObject["columns"].GetInt();

			if (!entityObject.HasMember("lastSliced") || !entityObject["lastSliced"].IsInt64()) {
				std::cerr << "No Last Sliced" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.lastModifiedTime = entityObject["lastSliced"].GetInt64();

		}

		void serializeAssetData(const animationClipAssetType& data, rapidjson::Value& assetObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator) {
			rapidjson::Value component{ rapidjson::kObjectType };

			rapidjson::Value stateName;
			stateName.SetString(rapidjson::StringRef(data.stateName.c_str(), data.stateName.size()));
			assetObject.AddMember("stateName", stateName, allocator);

			rapidjson::Value spriteSheetName;
			spriteSheetName.SetString(rapidjson::StringRef(data.spriteSheetName.c_str(), data.spriteSheetName.size()));
			assetObject.AddMember("spriteSheetName", spriteSheetName, allocator);

			rapidjson::Value duration;
			duration.SetFloat(data.duration);
			assetObject.AddMember("duration", duration, allocator);

			rapidjson::Value events{ rapidjson::kArrayType };
			for (const auto& event : data.events) {
				rapidjson::Value eventValue{ rapidjson::kObjectType };
				rapidjson::Value time;
				time.SetFloat(event.time);
				eventValue.AddMember("time", time, allocator);

				rapidjson::Value type;
				type.SetString(rapidjson::StringRef(event.type.c_str(), event.type.size()));
				eventValue.AddMember("type", type, allocator);

				rapidjson::Value functionName;
				functionName.SetString(rapidjson::StringRef(event.functionName.c_str(), event.functionName.size()));
				eventValue.AddMember("functionName", functionName, allocator);

				events.PushBack(eventValue, allocator);
			}
			assetObject.AddMember("events", events, allocator);

			rapidjson::Value sprites{ rapidjson::kArrayType };
			for (const auto& sprite : data.spriteMap) {
				rapidjson::Value spriteValue{ rapidjson::kObjectType };
				rapidjson::Value spriteID;
				spriteID.SetInt(sprite.first);
				spriteValue.AddMember("spriteID", spriteID, allocator);

				rapidjson::Value startTime;
				startTime.SetFloat(sprite.second.first);
				spriteValue.AddMember("startTime", startTime, allocator);

				rapidjson::Value endTime;
				endTime.SetFloat(sprite.second.second);
				spriteValue.AddMember("endTime", endTime, allocator);

				sprites.PushBack(spriteValue, allocator);
			}
			assetObject.AddMember("sprites", sprites, allocator);
		}

		void deserializeAssetData(clipEventsType& dataRef, const rapidjson::Value& entityObject) {
			if (!entityObject.HasMember("time") || !entityObject["time"].IsFloat()) {
				std::cerr << "No Event Time" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.time = entityObject["time"].GetFloat();

			if (!entityObject.HasMember("type") || !entityObject["type"].IsString()) {
				std::cerr << "No Rows" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			dataRef.type = entityObject["type"].GetString();

			if (!entityObject.HasMember("functionName") || !entityObject["functionName"].IsString()) {
				std::cerr << "No Function Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.functionName = entityObject["functionName"].GetString();


		}

		void deserializeAssetData(animationClipAssetType& dataRef, rapidjson::Value& entityObject) {

			if (!entityObject.HasMember("stateName") || !entityObject["stateName"].IsString()) {
				std::cerr << "No State Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.stateName = entityObject["stateName"].GetString();

			if (!entityObject.HasMember("spriteSheetName") || !entityObject["spriteSheetName"].IsString()) {
				std::cerr << "No Sprite Sheet Name" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.spriteSheetName = entityObject["spriteSheetName"].GetString();


			if (!entityObject.HasMember("duration") || !entityObject["duration"].IsFloat()) {
				std::cerr << "No Event Duration" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}
			dataRef.duration = entityObject["duration"].GetFloat();

			if (!entityObject["events"].IsArray()) {
				std::cerr << "No Events" << "Function: " << __FUNCSIG__ << std::endl;
				return;
			}

			if (entityObject.HasMember("events")) {
				const rapidjson::Value& events = entityObject["events"];
				for (rapidjson::SizeType i = 0; i < events.Size(); i++) {
					clipEventsType newEvent;
					deserializeAssetData(newEvent, events[i]);
					dataRef.events.push_back(newEvent);
				}
			}

			if (entityObject.HasMember("sprites")) {
				rapidjson::Value& sprites = entityObject["sprites"];
				for (rapidjson::SizeType i = 0; i < sprites.Size(); i++) {
					if (!sprites[i].HasMember("spriteID") || !sprites[i]["spriteID"].IsInt()) {
						std::cerr << "No sprite ID" << "Function: " << __FUNCSIG__ << std::endl;
						return;
					}
					if (!sprites[i].HasMember("startTime") || !sprites[i]["startTime"].IsFloat()) {
						std::cerr << "No sprite Start Time" << "Function: " << __FUNCSIG__ << std::endl;
						return;
					}
					if (!sprites[i].HasMember("endTime") || !sprites[i]["endTime"].IsFloat()) {
						std::cerr << "No sprite End Time" << "Function: " << __FUNCSIG__ << std::endl;
						return;
					}

					dataRef.spriteMap[sprites[i]["spriteID"].GetInt()] = { sprites[i]["startTime"].GetFloat(), sprites[i]["endTime"].GetFloat() };

				}
			}
		}




	}
}