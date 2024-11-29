#include "InputLogic.h"
#include "Engine.h"

namespace png {

	void inputLogicSystemType::init() {
		InputHandler::dispatcher.registerListener(
			typeid(InputEvents::KeyEvent),
			std::bind(&png::inputLogicSystemType::altTabKeyCheck, this, std::placeholders::_1)
		);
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
		inputLogicSystemType::init();
		setSignature(componentIDType::kPosition);
	}

	void editorInputLogicSystemType::update() {		
		inputLogicSystemType::update();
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
	//void inputLogicSystemType::processEvent(baseEventType event) {
	//}

	//void inputLogicSystemType::windowFocusCallback(GLFWwindow* window, int focused) {
	//	if (focused) {
	//		std::cout << "Window gained focus\n";
	//		// Resume game logic, rendering, etc.
	//	}
	//	else {
	//		std::cout << "Window lost focus\n";
	//		// Pause game logic, mute audio, etc.
	//	}
	//}

	void inputLogicSystemType::altTabKeyCheck(const InputEvents::Event& event) {
		static bool altPressed = false;

		const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
		if (inputLogicSystemType::isFocused) {
			std::cout << "Window focus status: " << inputLogicSystemType::isFocused<< '\n';

			// Check if the Alt key is pressed or released
			if (keyEvent.key == GLFW_KEY_LEFT_ALT) {
				altPressed = (keyEvent.action == InputEvents::Action::PRESS);
				if (altPressed) {
					std::cout << "Alt key is pressed.\n";
				}
			}
			
			// Check if the Tab key is pressed while Alt is held
			if (keyEvent.key == GLFW_KEY_TAB && altPressed) {
				if (keyEvent.action == InputEvents::Action::PRESS) {
					std::cout << "Tab key is pressed while Alt is held.\n";
				}
			}
			// Reset Alt key state when the window loses focus
			altPressed = false;
		}
		else {
			//inputLogicSystemType::isMinimiseScreen(GLFWwindow * window);

		}
	}

	bool inputLogicSystemType::isFocused(GLFWwindow* window) {
		return glfwGetWindowAttrib(window, GLFW_FOCUSED);
	}

	void inputLogicSystemType::isMinimiseScreen(GLFWwindow* window) {
		glfwIconifyWindow(window);
	}
}