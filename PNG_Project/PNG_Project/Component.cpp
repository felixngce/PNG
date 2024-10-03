#pragma once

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