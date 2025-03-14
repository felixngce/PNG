/* Start Header
*****************************************************************/
/*!
\file	InputLogic.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
		Tay Hui Shi Sherrayne Chloe, 2301535, tay.h
\para	f.ng@digipen.edu
		tay.h@digipen.edu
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
#include "SceneManager.h"

namespace png { 

	void inputLogicSystemType::init() {
		InputHandler::dispatcher.registerListener(
			typeid(InputEvents::KeyEvent),
			std::bind(&png::inputLogicSystemType::altTabKeyCheck, this, std::placeholders::_1)
		);

		// space key press
		InputHandler::dispatcher.registerListener(
			typeid(InputEvents::KeyEvent),
			std::bind(&png::inputLogicSystemType::spaceKeyCheck, this, std::placeholders::_1)
		);

		// escape key press
		InputHandler::dispatcher.registerListener(
			typeid(InputEvents::KeyEvent),
			std::bind(&png::inputLogicSystemType::escKeyCheck, this, std::placeholders::_1)
		);

		InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), [this](const InputEvents::Event& event) {
			if (const auto* keyEvent = dynamic_cast<const InputEvents::KeyEvent*>(&event)) {
				if (keyEvent->isKeyPressed(GLFW_KEY_0)) {
					InputHandler::fade = true;
				}

				if (keyEvent->isKeyPressed(GLFW_KEY_SPACE)) {
					InputHandler::spaceIsPressed = true;
				}
				else { InputHandler::spaceIsPressed = false; }

				if (keyEvent->isKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
					InputHandler::shiftIsPressed = true;
				}
				else { InputHandler::shiftIsPressed = false; }

			}
		});
	}

	void inputLogicSystemType::update() {
		//check for 
		//static const sceneManagerType& sceneMgr{ componentFactory };

	/*	if (InputHandler::faded == true) {
			sceneMgr.changeScene("/");
		}*/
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
				if (InputHandler::isMouseInScene) {
					float camOrthoSize = engineType::getOrthographicSize();
					float newOrthoSize = camOrthoSize + (float)mouseEvent->yoffset * -10.f;
					newOrthoSize = std::clamp(newOrthoSize, 10.f, 3000.f);
					engineType::setOrthographicSize(newOrthoSize);
				}
			}
		});
	}


	void editorInputLogicSystemType::update() {		
		inputLogicSystemType::update();
		// If entity is selected AND left mouse is hold
		if ((!InputHandler::spaceIsPressed) && !InputHandler::shiftIsPressed && InputHandler::isEntityDragging 
				&& HUDSystem::getSelectedEntity() < componentFactory.getMaxEntity()) {
			//std::cout << "only moouse click" << std::endl;
			double mouseX{}, mouseY{};
	
		ImVec2 prevMouse{ InputHandler::mousePrevPos };

			// Get the current mouse position in scene coordinates
			InputHandler::getScenePosition(mouseX, mouseY);


			// Calculate the mouse offset in screen space (pixels)
			float mouseOffsetX = static_cast<float>(mouseX - InputHandler::mousePrevPos.x) + GLHelper::width/2;
			float mouseOffsetY = -static_cast<float>(InputHandler::mousePrevPos.y - mouseY)  + GLHelper::height / 2;

			// Convert mouse offset from screen space to world space
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));

			// Apply the mouse offset to the selected entity's position
			inputLogicSystemType::addOntoEntityPos(HUDSystem::getSelectedEntity(), mouseOffsetX, mouseOffsetY);

		}

		//if ((!InputHandler::spaceIsPressed) && !InputHandler::shiftIsPressed && InputHandler::isCameraDragging) {
		//	//std::cout << "only moouse click" << std::endl;
		//	double mouseX{}, mouseY{}; 
		//	ImVec2 prevMouse{ InputHandler::mousePrevPos };

		//	InputHandler::getScenePosition(mouseX, mouseY);
		//	// Calculate the mouse offset in screen space (pixels)
		//	float mouseOffsetX = static_cast<float>(mouseX - InputHandler::mousePrevPos.x) + GLHelper::width / 2;
		//	float mouseOffsetY = -static_cast<float>(InputHandler::mousePrevPos.y - mouseY) + GLHelper::height / 2;
		//	engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));
		//	
		//	float camX{}, camY{};
		//	engineType::getCameraPosition(camX, camY);
		//	engineType::setCameraPosition(camX - mouseOffsetX, camY - mouseOffsetY);
		//}

		// if space is pressed
		//if (InputHandler::spaceIsPressed) {
			//std::cout << "space pressed" << std::endl;
			// if object is selected and mouse press and hold, drag to scale and rotate object

		if (InputHandler::spaceIsPressed && HUDSystem::getSelectedEntity() < componentFactory.getMaxEntity() &&
			ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
			ImVec2 prevMouse{ InputHandler::mousePrevPos };
			double mouseX{}, mouseY{};
			InputHandler::getScenePosition(mouseX, mouseY);

			// Mouse offset (change in position)
			float mouseOffsetX = static_cast<float>(mouseX - InputHandler::mousePrevPos.x) + GLHelper::width / 2;
			float mouseOffsetY = -static_cast<float>(InputHandler::mousePrevPos.y - mouseY) + GLHelper::height / 2;

			// Convert screen coordinates to world coordinates
			engineType::screenToWorldCoords(mouseOffsetX, mouseOffsetY,
				static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));

			//std::cout << "mouse click obj" << std::endl;

			// Adjust rotation based on horizontal mouse movement
				
			// if shift is press
			//std::cout << "space and shift pressed and left pressed" << std::endl;
			if (InputHandler::spaceIsPressed && InputHandler::shiftIsPressed) {
				// Rotate the object if Shift is held
				float rotationDeltaY = mouseOffsetY * 0.1f; // Sensitivity
				float rotationDeltaX = mouseOffsetX * 0.1f;
				float newRotationX = HUDSystem::getRotation() + rotationDeltaX;
				float newRotationY = HUDSystem::getRotation() + rotationDeltaY;
				//float newRotationY = HUDSystem::getRotation() + rotationDeltaY;

				if (HUDSystem::getSelectedEntity() != static_cast<std::size_t>(-1)) {
					xformComponentType xformData;
					xformData.rotation = newRotationX;
					xformData.rotation = newRotationY;
					xformData.scale.x = HUDSystem::getScaleX();
					xformData.scale.y = HUDSystem::getScaleY();

					componentFactory.setComponent<xformComponentType>(HUDSystem::getSelectedEntity(), xformData);
					HUDSystem::setRotation(newRotationY);
					HUDSystem::setRotation(newRotationX);
				}
			}
			// reset shift is pressed
			//InputHandler::shiftIsPressed = false;

			if (!InputHandler::shiftIsPressed) { 
				InputHandler::shiftIsPressed = false; 
			}

			if (InputHandler::spaceIsPressed && !InputHandler::shiftIsPressed) {
				//std::cout << "space pressed but shift not pressed but left key pressed" << std::endl;
				// Scale the object if Shift is NOT held
				/*float scaleDeltaX = mouseOffsetX * 0.01f;
				float scaleDeltaY = mouseOffsetY * 0.01f;*/
				float scaleDelta = mouseOffsetY * 0.01f;
				/*float newScaleX = HUDSystem::getScaleX() + scaleDeltaX;
				float newScaleY = HUDSystem::getScaleY() + scaleDeltaY;*/
				float newScale = HUDSystem::getScaleX() + scaleDelta;

				// Ensure scale values remain positive (to avoid flipping)
				/*newScaleX = std::max(0.1f, newScaleX);
				newScaleY = std::max(0.1f, newScaleY);*/
				newScale = std::max(0.1f, newScale);

				if (HUDSystem::getSelectedEntity() != static_cast<std::size_t>(-1)) {
					xformComponentType xformData;
					xformData.rotation = HUDSystem::getRotation();
					/*xformData.scale.x = newScaleX;
					xformData.scale.y = newScaleY;*/
					xformData.scale.x = newScale;
					xformData.scale.y = newScale;

					componentFactory.setComponent<xformComponentType>(HUDSystem::getSelectedEntity(), xformData);
					HUDSystem::setScale(newScale, newScale);
				}

			}

			// reset mouse drag to avoid cumulative changes
			ImGui::ResetMouseDragDelta();
		}

		//}
		// need false so the space can unspace
		//InputHandler::spaceIsPressed = false;
		if (!InputHandler::spaceIsPressed) { 
			InputHandler::spaceIsPressed = false; 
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
		//std::cout << (inputLogicSystemType::isFocused ? "true" : "false") << std::endl;
		if (true) {
			
			//std::cout << "Window focus status: " << inputLogicSystemType::isFocused<< '\n';

			// Check if the Alt key is pressed or released
			if (keyEvent.key == GLFW_KEY_LEFT_ALT) {
				altPressed = (keyEvent.action == InputEvents::Action::PRESS);
				if (altPressed) {
					//std::cout << "Alt key is pressed.\n";
				}
			}
			
			// Check if the Tab key is pressed while Alt is held
			if (keyEvent.key == GLFW_KEY_TAB && altPressed) {
				if (keyEvent.action == InputEvents::Action::PRESS) {
					//std::cout << "Tab key is pressed while Alt is held.\n";
				}
			}
			// Reset Alt key state when the window loses focus
			altPressed = false;
		}
		else {
			//inputLogicSystemType::isMinimiseScreen(GLFWwindow * window);

		}
	}

	void inputLogicSystemType::spaceKeyCheck(const InputEvents::Event& event) {
		
		static bool spacePressed = false;

		const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
		
		//if (true) {

		// Check if the space key is pressed and hold or released
		if (keyEvent.key == GLFW_KEY_SPACE) {
				
			/*if (keyEvent.action == InputEvents::Action::PRESS || keyEvent.action == InputEvents::Action::REPEAT) {
				std::cout << "Holding space...\n";
				spacePressed = true;
			}
			else if (keyEvent.action == InputEvents::Action::RELEASE) {
				std::cout << "Space key released.\n";
				spacePressed = false;
			}*/
		}
		//}
	}

	bool isPaused;

	void inputLogicSystemType::escKeyCheck(const InputEvents::Event& event) {

		static bool escPressed = false;

		const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);

		// Check if the esc key is pressed and hold or released

		if (keyEvent.key == GLFW_KEY_ESCAPE) {
			//escPressed = (keyEvent.action == InputEvents::Action::PRESS);
			//if (escPressed) {
			//	std::cout << "esp key is pressed.\n";
			//	isPaused = !isPaused;
			//	// TODO uncomment this aft pausescreen can show
			//	//togglePauseState(isPaused);
			//}
			//std::cout << "esp key is pressed.\n";
			
		}
		escPressed = false;
		if (!isPaused) return;
		
	}

	

	bool inputLogicSystemType::isFocused(GLFWwindow* window) {
		return glfwGetWindowAttrib(window, GLFW_FOCUSED);
	}

	void inputLogicSystemType::isMinimiseScreen(GLFWwindow* window) {
		glfwIconifyWindow(window);
	}
}
