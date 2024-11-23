#include "NewInputHandler.h"
#include "Debug.h"
#include <GLFW/glfw3.h>
#include <typeindex>
#include <iostream>
#include "engine.h"

// Static member initialization
InputEvents::Dispatcher InputHandler::dispatcher;
// Static member variable definitions
double InputHandler::m_mouseX = 0.0;
double InputHandler::m_mouseY = 0.0;
double InputHandler::m_sceneX = 0.0;
double InputHandler::m_sceneY = 0.0;
bool InputHandler::spawning = false;
bool InputHandler::audio5 = false;
bool InputHandler::audio6 = false;
bool InputHandler::audio7 = false;
bool InputHandler::isDragging = false;
bool InputHandler::isMouseInScene = false;
bool InputHandler::isLMouseReleased = false;
double InputHandler::mouseDragPressPosx{ 0 };
double InputHandler::mouseDragPressPosy{ 0 };
double InputHandler::mouseDragReleasePosx{ 0 };
double InputHandler::mouseDragReleasePosy{ 0 };
ImVec2 InputHandler::mouseDragOffset{ 0,0 };
ImVec2 InputHandler::mousePrevPos{ 0,0 };


void InputHandler::init(GLFWwindow* window) {
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
}

// Helper function to convert GLFW action to custom Action enum
InputEvents::Action InputHandler::convertGLFWAction(int action) {
    switch (action) {
    case GLFW_PRESS: return InputEvents::Action::PRESS;
    case GLFW_RELEASE: return InputEvents::Action::RELEASE;
    case GLFW_REPEAT: return InputEvents::Action::REPEAT;
    default: return InputEvents::Action::RELEASE;  // Default if unknown
    }
}
// Key callback function
void InputHandler::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)window; (void)scancode; (void)mods;
    // Convert GLFW action to custom Action enum
    InputEvents::Action customAction = convertGLFWAction(action);

    // Create a KeyEvent with the converted action
    InputEvents::KeyEvent event(key, customAction);

    // Dispatch the KeyEvent to all registered listeners
    dispatcher.dispatch(event);
}

void onKeyPress(const InputEvents::Event& event) {
    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

    // Check if the key is a printable character
    std::string keyChar;
    std::string keyOutput;
    if ((keyEvent.key > GLFW_KEY_SPACE) && (keyEvent.key <= GLFW_KEY_GRAVE_ACCENT)) {
        keyChar = static_cast<char>(keyEvent.key);
    }
    else {
        // Handle special keys by mapping their codes to names
        switch (keyEvent.key) {
        case GLFW_KEY_ENTER: keyChar = "Enter"; break;
        case GLFW_KEY_ESCAPE: keyChar = "Escape"; break;
        case GLFW_KEY_BACKSPACE: keyChar = "Backspace"; break;
        case GLFW_KEY_TAB: keyChar = "Tab"; break;
        case GLFW_KEY_UP: keyChar = "Up Arrow"; break;
        case GLFW_KEY_DOWN: keyChar = "Down Arrow"; break;
        case GLFW_KEY_LEFT: keyChar = "Left Arrow"; break;
        case GLFW_KEY_RIGHT: keyChar = "Right Arrow"; break;
        case GLFW_KEY_LEFT_SHIFT: keyChar = "Left Shift"; break;
        case GLFW_KEY_RIGHT_SHIFT: keyChar = "Right Shift"; break;
        case GLFW_KEY_LEFT_CONTROL: keyChar = "Left Ctrl"; break;
        case GLFW_KEY_RIGHT_CONTROL: keyChar = "Right Ctrl"; break;
        case GLFW_KEY_SPACE: keyChar = "Space"; break;
            // Add more special keys as needed
        default: keyChar = "Special Key"; break;
        }
    }

    keyOutput = "Key Event - Key: " + keyChar
        + ", Action: "
        + (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
            keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat");
    debug.addOutput(keyOutput);
}

// Mouse button callback function
void InputHandler::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    (void)window; (void)mods;
    // Convert GLFW action to our custom Action enum
    InputEvents::Action customAction = convertGLFWAction(action);

    // Create a MouseButtonEvent with the converted action
    InputEvents::MouseButtonEvent event(button, customAction);

    // Dispatch the MouseButtonEvent to all registered listeners
    dispatcher.dispatch(event);
}

void onMouseButtonPress(const InputEvents::Event& event) {
    const auto& mouseEvent = static_cast<const InputEvents::MouseButtonEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

    std::string mouseButtonName;
    std::string mouseOutput;

    switch (mouseEvent.button) {
    case GLFW_MOUSE_BUTTON_LEFT:   mouseButtonName = "Left Button"; break;
    case GLFW_MOUSE_BUTTON_RIGHT:  mouseButtonName = "Right Button"; break;
    case GLFW_MOUSE_BUTTON_MIDDLE: mouseButtonName = "Middle Button"; break;
    default: mouseButtonName = "Unknown Button"; break;
    }

    // Print the mouse event details
   mouseOutput = "Mouse Button Event - Button: " + mouseButtonName
        + ", Action: "
        + (mouseEvent.action == InputEvents::Action::PRESS ? "Press" :
            mouseEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat");
   debug.addOutput(mouseOutput);
}


// Scroll callback function
void InputHandler::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    (void)window;
    InputEvents::MouseScrollEvent event(xoffset, yoffset);
    dispatcher.dispatch(event);
}

// Cursor position callback function
void InputHandler::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    (void)window;
    // Update the stored mouse position
    m_mouseX = xpos;
    m_mouseY = ypos;

    // Create and dispatch a MouseMoveEvent with the current position
    InputEvents::MouseMoveEvent event(xpos, ypos);
    dispatcher.dispatch(event);
}
// Gets mouse position relative to the game screen
// Game screen origin at TOP LEFT, y increases downwards
void InputHandler::getMousePosition(double& x, double& y) {
    
    x = m_mouseX;
    y = m_mouseY;
    ImVec2 screenPos = png::engineType::getWindowPosition();

    ImVec2 screenSize = ImGui::GetWindowSize();
    //ImVec2 screenSize = png::engineType::getAvailableSize();

    x -= screenPos.x;
    y -= screenPos.y;

    //mouse position will start from 0,0 in the screen.
 
}

void InputHandler::getScenePosition(double& x, double& y) {
    x = m_sceneX;
    y = m_sceneY;
}

bool InputHandler::isMouseInScreen(ImVec2 screenPos, ImVec2 screenSize) {

    // Get the current mouse position
    double mousePosx{ 0 };
    double mousePosy{ 0 };
    InputHandler::getMousePosition(mousePosx, mousePosy);
	//std::cout << "Mouse Position X: " << mousePosx << ", Mouse Position Y: " << mousePosy << "\n";
    //std::cout << " Scene Mouse Update \n";

	//=======================================TRANSFORM MOUSE POSITION TO SCENE POSITION=======================================
    m_sceneX = mousePosx / screenSize.x * png::GLHelper::width;
    m_sceneY = png::GLHelper::height - (mousePosy / screenSize.y * png::GLHelper::height);
    //=======================================TRANSFORM MOUSE POSITION TO SCENE POSITION=======================================

    // Check if the mouse is inside the image area
    // windowPos is bottomleft
    //isMouseInScene = (mousePosx + screenPos.x >= screenPos.x && mousePosx + screenPos.x <= screenPos.x + screenSize.x &&
    //    mousePosy + screenPos.y  <= screenPos.y && mousePosy + screenPos.y  >= screenPos.y - screenSize.y);

	isMouseInScene = (m_sceneX >= 0 && m_sceneX <= png::GLHelper::width &&
		m_sceneY >= 0 && m_sceneY <= png::GLHelper::height);
	std::cout << "Is Mouse in Scene: " << isMouseInScene << "\n";

    // Handle mouse input if inside
    if (isMouseInScene) {
        /*pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
        std::string mousePositionOutput;
        mousePositionOutput = "Current mouse Position: (" + std::to_string(mousePosx)
            + ", " + std::to_string(-(mousePosy)) + ")" + "\n";
        debug.addOutput(mousePositionOutput);*/
        return true;
    }
    return false;
}
// Listener function for MouseMoveEvent
void onMouseMove(const InputEvents::Event& event) {
    const auto& moveEvent = static_cast<const InputEvents::MouseMoveEvent&>(event);
    /*pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

        std::string mousePositionOutput;
        mousePositionOutput = "Current mouse Position: (" + std::to_string(moveEvent.getX())
            + ", " + std::to_string(moveEvent.getY()) + ")" + "\n";
        debug.addOutput(mousePositionOutput);*/

}


void InputEvents::Dispatcher::registerListener(const std::type_index& eventType, EventCallback callback) {
    listeners[eventType].push_back(std::move(callback));
}

void  InputEvents::Dispatcher::dispatch(const Event& event) {
    auto it = listeners.find(typeid(event));
    if (it != listeners.end()) {
        for (auto& callback : it->second) {
            callback(event);
        }
    }
}

void onObjectSpawn(const InputEvents::Event& event) {

    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

    // Check if the key is a printable character
    std::string keyChar;
    std::string objectSpawnOutput;
    if (keyEvent.key == GLFW_KEY_B) {
        InputHandler::spawning = true;
        keyChar = static_cast<char>(keyEvent.key);
        objectSpawnOutput = "Object Spawn - Key: " + keyChar
                            + ", Action: "
                            + (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
                               keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat")
                            + ", Objects Spawning = " + std::to_string(InputHandler::spawning) + "\n";
        debug.addOutput(objectSpawnOutput);
    }

}
void onScroll(const InputEvents::Event& event) {
    const auto& scrollEvent = static_cast<const InputEvents::MouseScrollEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    std::string scrollOutput;
    // Use debug to output the scroll offsets (xoffset and yoffset)
    scrollOutput = "Scroll Event - X Offset: " + std::to_string(scrollEvent.xoffset)
                 + ", Scroll Event - Y Offset: " + std::to_string(scrollEvent.yoffset);
    debug.addOutput(scrollOutput);
 }

// For selecting entity
void onLMouseReleaseSelectingEntity(const InputEvents::Event& event) {
    if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseButtonEvent*>(&event)) {
		if (mouseEvent->action == InputEvents::Action::RELEASE) {
            if (InputHandler::isMouseInScene) {
                InputHandler::isLMouseReleased = true;
            }
		}
		else {
			InputHandler::isLMouseReleased = false;

		}
    }
}

void onDragAndDrop(const InputEvents::Event& event) {
    //const auto& moveEvent = static_cast<const InputEvents::MouseMoveEvent&>(event);
    if (InputHandler::isMouseInScene) {
        if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseButtonEvent*>(&event)) {

            pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
            std::string dragOutput;

            
            if (mouseEvent->action == InputEvents::Action::PRESS) {
                // Get the current mouse position
                InputHandler::isDragging = true;  // Start dragging


                // Use debug to output the scroll offsets (xoffset and yoffset)
                dragOutput = "Dragging is: " + std::to_string(InputHandler::isDragging) + "Mouse Position X: " + std::to_string(InputHandler::mouseDragPressPosx)
                    + ", Mouse Position Y: " + std::to_string(InputHandler::mouseDragPressPosy);
                debug.addOutput(dragOutput);


                /*std::cout << "Dragging is: " << std::to_string(InputHandler::isDragging) << "Mouse Position X: " << std::to_string(mouseDragPressPosx)
                    + ", Mouse Position Y: " << std::to_string(mouseDragPressPosy);*/

            }
            //
            else if (mouseEvent->action == InputEvents::Action::RELEASE) {
                InputHandler::isDragging = false; // Stop dragging
                InputHandler::getScenePosition(InputHandler::mouseDragReleasePosx, InputHandler::mouseDragReleasePosy);

                dragOutput = "Dragging is: " + std::to_string(InputHandler::isDragging) + "Mouse Position X: " + std::to_string(InputHandler::mouseDragReleasePosx)
                    + ", Mouse Position Y: " + std::to_string(InputHandler::mouseDragReleasePosy);
                debug.addOutput(dragOutput);

            }
            //if (InputHandler::isDragging) {
            //    InputHandler::getScenePosition(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
            //    InputHandler::mouseDragOffset = ImVec2(InputHandler::mouseDragPressPosx - InputHandler::mousePrevPos.x, InputHandler::mouseDragPressPosy - (InputHandler::mousePrevPos.y));
            //    std::cout << "\nPress x: " << InputHandler::mouseDragPressPosx << ", Press y: " << InputHandler::mouseDragPressPosy;
            //    std::cout << "\nRelease x: " << InputHandler::mouseDragReleasePosx << ", Release y: " << InputHandler::mouseDragReleasePosy;
            //    std::cout << "\nOffset x: " << InputHandler::mouseDragOffset.x << ", Offset y: " << InputHandler::mouseDragOffset.y;
            //    InputHandler::mouseDragOffset = { 0.0, 0.0 };
            //    InputHandler::mousePrevPos = ImVec2(InputHandler::mouseDragPressPosx, InputHandler::mouseDragPressPosy);
            //}

        }
        else {
            return;
        }
    }

}

void audioKeyPress(const InputEvents::Event& event) {

    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    //Check if the key is a printable character
    std::string output;
    if (keyEvent.key == GLFW_KEY_5) {
		InputHandler::audio5 = true;
        std::cout << "5 is pressed";
        output = "MUSIC";
        debug.addOutput(output);

    }
	if (keyEvent.key == GLFW_KEY_6) {
		InputHandler::audio6 = true;
		std::cout << "6 is pressed";
		output = "SFX";
		debug.addOutput(output);
	}
	if (keyEvent.key == GLFW_KEY_7) {
		InputHandler::audio7 = true;
		std::cout << "7 is pressed";
		output = "MUTE";
		debug.addOutput(output);
	}

}





