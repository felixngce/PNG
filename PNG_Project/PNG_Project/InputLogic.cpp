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
		if (InputHandler::isEntityDragging) {
			double mouseX{}, mouseY{};
			InputHandler::getScenePosition(mouseX, mouseY);
			
			std::cout << std::endl << std::endl;
			float mouseOffsetX = (float)mouseX - InputHandler::mousePrevPos.x;
			float mouseOffsetY = InputHandler::mousePrevPos.y - (float)mouseY;
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, GLHelper::width, GLHelper::height);
			std::cout << "Mouse offset: " << mouseOffsetX << " " << mouseOffsetY << std::endl;
			inputLogicSystemType::addOntoEntityPos(engineType::getSelectedEntity(), mouseOffsetX, mouseOffsetY);


			//std::cout << "Mouse offset: " << mouseOffsetX << " " << mouseOffsetY << std::endl;


			//std::cout << "Mouse position: " << mouseX << " " << mouseY << std::endl;
		}
	}

	void editorInputLogicSystemType::terminate() {
	}
	//void inputLogicSystemType::processEvent(baseEventType event) {
	//}
}