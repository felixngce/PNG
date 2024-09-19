#pragma once

#include "Component.h"

namespace png {
	void componentDataBaseType::setID(componentIDType newComponentID) {
		this->componentID = newComponentID;
		return;
	}
	
	const componentIDType& componentDataBaseType::getID() {
		return componentID;
	}

	void componentManagerType::deleteAllData(entityType entityID) {
		for (std::unique_ptr<componentDataBaseType>& component : componentArray) {
			component->deleteData(entityID);
		}
		return;
	}

}