#pragma once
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
	void componentDataBaseType::setID(componentIDType newComponentID) {
		this->componentID = newComponentID;
		return;
	}
	
	const componentIDType& componentDataBaseType::getID() {
		return componentID;
	}

	void componentManagerType::deleteData(entityType entityID, componentIDType componentID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->deleteData(entityID);
		return;
	}

	void componentManagerType::cloneData(componentIDType componentID, entityType dstEntityID, entityType srcEntityID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->cloneData(dstEntityID, srcEntityID);
		return;
	}

	void componentManagerType::serilaizeComponent(rapidjson::Document& document, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator, entityType entityID, componentIDType componentID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->serializeComponent(document, allocator, entityID);
		return;
	}

	void componentManagerType::deserializeComponent(rapidjson::Document& document, entityType entityID, componentIDType componentID) {
		std::size_t castedComponentID = static_cast<std::size_t>(componentID);
		std::unique_ptr<componentDataBaseType>& component = componentArray[castedComponentID - 1];
		component->deserializeComponent(document, entityID);
		return;
	}


}