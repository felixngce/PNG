/* Start Header
*****************************************************************/
/*!
\file Component.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for
the component creation, deletions, serialization and deserialization
based on the entity data. 

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Component.h"
#include "Entity.h"

namespace png {
	bool nameComponentType::operator==(const nameComponentType& other) const {
		return name == other.name;
	}
	bool colorComponentType::operator==(const colorComponentType& other) const {
		return r == other.r && g == other.g && b == other.b && a == other.a;
	}
	bool colorComponentType::operator!=(const colorComponentType& other) const {
		return !(*this == other);
	}
	bool positionComponentType::operator==(const positionComponentType& other) const{
		return pos == other.pos && layer == other.layer;
	}
	bool xformComponentType::operator==(const xformComponentType& other) const{
		return scale == other.scale && rotation == other.rotation;
	}
	bool velocityComponentType::operator==(const velocityComponentType& other) const {
		return velocity == other.velocity;
	}
	bool xformMatrixComponentType::operator==(const xformMatrixComponentType& other) const {
		return false;

	}
	bool textureComponentType::operator==(const textureComponentType& other) const {
		return textureName == other.textureName;
	}
	bool spriteSheetComponentType::operator==(const spriteSheetComponentType& other) const {
		return animationSpeed == other.animationSpeed && columns == other.columns && rows == other.rows;
	}
	bool spriteSheetComponentType::operator!=(const spriteSheetComponentType& other) const {
		return !(*this == other);
	}
	bool boxCollider2DComponentType::operator==(const boxCollider2DComponentType& other) const {
		return height == other.height && width == other.width && isGrid == other.isGrid;
	}
	bool scriptComponentType::operator==(const scriptComponentType& other) const {
		return scriptName == other.scriptName && std::equal(referencedEntity.begin(), referencedEntity.end(), other.referencedEntity.begin());
	}
	bool animatorComponentType::operator==(const animatorComponentType& other) const {
		return controller == other.controller;
	}

	void componentDataBaseType::setID(componentIDType newComponentID) {
		this->componentID = newComponentID;
		return;
	}
	
	const componentIDType& componentDataBaseType::getID() {
		return componentID;
	}
	
	void componentManagerType::cloneData(componentIDType componentID, entityType dstEntityID, entityType srcEntityID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->cloneData(dstEntityID, srcEntityID);
		return;
	}

	void componentManagerType::serilaizeComponent(rapidjson::Value& entityObject, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID, componentIDType componentID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->serializeComponent(entityObject, allocator, entityID);
		return;
	}

	void componentManagerType::deserializeComponent(rapidjson::Value& entityObject, entityType entityID, componentIDType componentID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->deserializeComponent(entityObject, entityID);
		return;
	}

}