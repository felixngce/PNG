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
		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), [this](const InputEvents::Event& event) {
			if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseButtonEvent*>(&event)) {
				if (mouseEvent->button == GLFW_MOUSE_BUTTON_RIGHT && InputHandler::isMouseInScene) {
					if (mouseEvent->action == InputEvents::Action::PRESS) {
						InputHandler::isCameraDragging = true;
					}
					else if (mouseEvent->action == InputEvents::Action::RELEASE) {
						InputHandler::isCameraDragging = false;
					}
				}
			}
		});

		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseScrollEvent), [this](const InputEvents::Event& event) {
			if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseScrollEvent*>(&event)) {
				float camOrthoSize = engineType::getOrthographicSize();
				float newOrthoSize = camOrthoSize + (float)mouseEvent->yoffset * -10.f;
				newOrthoSize = std::clamp(newOrthoSize, 10.f, 3000.f);
				engineType::setOrthographicSize(newOrthoSize);
			}
		});
	}

	void editorInputLogicSystemType::update() {

		// If entity is selected AND left mouse is hold
		if (InputHandler::isEntityDragging) {
			double mouseX{}, mouseY{};
			InputHandler::getScenePosition(mouseX, mouseY);
			float mouseOffsetX = (float)mouseX - InputHandler::mousePrevPos.x;
			float mouseOffsetY = InputHandler::mousePrevPos.y - (float)mouseY;
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));
			inputLogicSystemType::addOntoEntityPos(engineType::getSelectedEntity(), mouseOffsetX, mouseOffsetY);

		}

		if (InputHandler::isCameraDragging) {
			double mouseX{}, mouseY{};
			InputHandler::getScenePosition(mouseX, mouseY);
			float mouseOffsetX = (float)mouseX - InputHandler::mousePrevPos.x;
			float mouseOffsetY = InputHandler::mousePrevPos.y - (float)mouseY;
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));
			
			float camX{}, camY{};
			engineType::getCameraPosition(camX, camY);
			engineType::setCameraPosition(camX - mouseOffsetX, camY - mouseOffsetY);
		}


	}

	void editorInputLogicSystemType::terminate() {
	}
	//void inputLogicSystemType::processEvent(baseEventType event) {
	//}
}