/* Start Header
*****************************************************************/
/*!
\file	InputLogic.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   30/11/2024
\
\brief This contains defines for the input logic of the
engine. It includes the init, update, terminate function, as
well as other functions for input logic.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file headers
#include "InputLogic.h"
#include "Engine.h"

namespace png {

	void inputLogicSystemType::init() {
	}

	void inputLogicSystemType::update() {
	}

	void inputLogicSystemType::terminate() {
	}

	void inputLogicSystemType::addOntoEntityPos(entityType entityID, float x, float y) {
		positionComponentType position = componentFactory.getComponentData<positionComponentType>(entityID);

		position.pos.x += x;
		position.pos.y += y;

		componentFactory.setComponent<positionComponentType>(entityID, position);
	}
	void editorInputLogicSystemType::init() {
		setSignature(componentIDType::kPosition);
	}

	void editorInputLogicSystemType::update() {

		// If entity is selected AND left mouse is hold
		if (InputHandler::isEntityDragging) {
			double mouseX{}, mouseY{};
			InputHandler::getScenePosition(mouseX, mouseY);
			
			std::cout << std::endl << std::endl;
			float mouseOffsetX = (float)mouseX - InputHandler::mousePrevPos.x;
			float mouseOffsetY = InputHandler::mousePrevPos.y - (float)mouseY;
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, GLHelper::width, GLHelper::height);
			inputLogicSystemType::addOntoEntityPos(engineType::getSelectedEntity(), mouseOffsetX, mouseOffsetY);

		}
	}

	void editorInputLogicSystemType::terminate() {
	}
}
