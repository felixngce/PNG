#include "InputHandler.h"
#include <iostream>
#include "Engine.h"
#include "ImGui/imgui.h"

// Static member initialization
double InputHandler::m_mouseX = 0.0;
double InputHandler::m_mouseY = 0.0;

double InputHandler::m_scrollXOffset = 0.0;
double InputHandler::m_scrollYOffset = 0.0;

std::unordered_map<int, bool> InputHandler::keyStates;

//Constructor
void InputHandler::init(GLFWwindow* window){

    m_window = window;
	// Mark the window parameter as unused to silence the warning
	//(void)window;

	// Set the key callback to handle keyboard events
	glfwSetKeyCallback(window, keyCallback);

	// Set the mouse button callback to handle mouse button events
	glfwSetMouseButtonCallback(window, mouseButtonCallback);

	// Set the scroll callback to handle scroll events
	glfwSetScrollCallback(window, scrollCallback);

	// Set the cursor position callback to handle mouse movement events
	glfwSetCursorPosCallback(window, cursorPositionCallback);

}
// Constructor
//InputHandler::InputHandler(GLFWwindow* window) : m_window(window){
//    // Mark the window parameter as unused to silence the warning
//    (void)window; 
//
//    // Set the key callback to handle keyboard events
//    glfwSetKeyCallback(window, keyCallback);
//
//    // Set the mouse button callback to handle mouse button events
//    glfwSetMouseButtonCallback(window, mouseButtonCallback);
//
//    // Set the scroll callback to handle scroll events
//    glfwSetScrollCallback(window, scrollCallback);
//
//    // Set the cursor position callback to handle mouse movement events
//    glfwSetCursorPosCallback(window, cursorPositionCallback);
//}

bool InputHandler::isKeyPressed(int key)const {
	if (keyStates.find(key) != keyStates.end()) {
		return keyStates.at(key);
	}
    return false;
}

void InputHandler::setKeyPressed(int key, bool toSet) {
    keyStates[key] = toSet;
}

// Static key callback function
void InputHandler::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // Check if the key is a printable character (between space and grave accent)
    if ((key > GLFW_KEY_SPACE) && (key <= GLFW_KEY_GRAVE_ACCENT)) {
        // Switch based on the action (press, release, repeat)
        switch (action) {
        case GLFW_PRESS:
            // If key is pressed, print its character value
			std::cout << "Key state before: " << keyStates[key] << std::endl;
            keyStates[key] = (keyStates[key] == GL_TRUE) ? GL_FALSE : GL_TRUE;
			std::cout << "Key state after: " << keyStates[key] << std::endl;
            std::cout << "Key pressed: " << static_cast<char>(key) << std::endl;
            break;

        case GLFW_RELEASE:
            // If key is released, print its character value
			keyStates[key] = false;
            std::cout << "Key released: " << static_cast<char>(key) << std::endl;
            break;

        case GLFW_REPEAT:
            // If key is held down (repeat event), print its character value
            std::cout << "Key repeated: " << static_cast<char>(key) << std::endl;
            break;

        default:
            // If the action is unrecognized, print an "Unknown action" message
            std::cout << "Unknown action" << std::endl;
            break;
        }
    }

    // Handle special keys that are not printable, such as Escape, Enter, and arrow keys
    else {
        // Switch based on the specific key
        switch (key) {
        case GLFW_KEY_ESCAPE:
            // Handle Escape key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Escape key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Escape key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Escape key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_ENTER:
            // Handle Enter key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Enter key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Enter key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Enter key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_SPACE:
            // Handle Space key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Space key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Space key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Space key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_RIGHT:
            // Handle Right arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                keyStates[key] = (keyStates[key] == GL_TRUE) ? GL_FALSE : GL_TRUE;
                std::cout << "Right arrow key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                keyStates[key] = false;
                std::cout << "Right arrow key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Right arrow key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_LEFT:
            // Handle Left arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                keyStates[key] = (keyStates[key] == GL_TRUE) ? GL_FALSE : GL_TRUE;
                std::cout << "Left arrow key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                keyStates[key] = false;
                std::cout << "Left arrow key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Left arrow key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_UP:
            // Handle Up arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                keyStates[key] = (keyStates[key] == GL_TRUE) ? GL_FALSE : GL_TRUE;
                std::cout << "Up arrow key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                keyStates[key] = false;
                std::cout << "Up arrow key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Up arrow key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_DOWN:
            // Handle Down arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                keyStates[key] = (keyStates[key] == GL_TRUE) ? GL_FALSE : GL_TRUE;
                std::cout << "Down arrow key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                keyStates[key] = false;
                std::cout << "Down arrow key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Down arrow key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_LEFT_SHIFT:
        case GLFW_KEY_RIGHT_SHIFT:
            // Handle Shift key (both left and right) based on the (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Shift key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Shift key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Shift key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_LEFT_CONTROL:
        case GLFW_KEY_RIGHT_CONTROL:
            // Handle Control key (both left and right) based on the (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Control key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Control key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Control key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_LEFT_ALT:
        case GLFW_KEY_RIGHT_ALT:
            // Handle Alt key (both left and right) based on the action(press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                std::cout << "Alt key pressed" << std::endl;
                break;
            case GLFW_RELEASE:
                std::cout << "Alt key released" << std::endl;
                break;
            case GLFW_REPEAT:
                std::cout << "Alt key repeated" << std::endl;
                break;
            }
            break;

        default:
            // If the key is not specifically handled, print its key code
            std::cout << "Other key pressed: " << key << std::endl;
            break;
        }
    }

}

// Static mouse button callback function
void InputHandler::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    ImGuiIO& io = ImGui::GetIO();

    // Forward mouse button events to ImGui
    if (action == GLFW_PRESS)
        io.MouseDown[button] = true;
    else if (action == GLFW_RELEASE)
        io.MouseDown[button] = false;

    // Switch based on the action (either GLFW_PRESS or GLFW_RELEASE)
    switch (action) {
    
     // Case where a mouse button is pressed
    case GLFW_PRESS:  
        // Switch based on which mouse button was pressed
        switch (button) {

        case GLFW_MOUSE_BUTTON_LEFT:  // Left mouse button pressed
            std::cout << "Left mouse button pressed." << std::endl;
            break;

        case GLFW_MOUSE_BUTTON_RIGHT:  // Right mouse button pressed
            std::cout << "Right mouse button pressed." << std::endl;
            break;

        case GLFW_MOUSE_BUTTON_MIDDLE:  // Middle mouse button pressed
            std::cout << "Middle mouse button pressed." << std::endl;
            break;

        default:  // Any other mouse button not handled pressed 
            std::cout << "Other mouse button pressed." << std::endl;
            break;
        }
        break;

    // Case where a mouse button is released
    case GLFW_RELEASE:  
        // Switch based on which mouse button was released
        switch (button) {

        case GLFW_MOUSE_BUTTON_LEFT:  // Left mouse button released
            std::cout << "Left mouse button released." << std::endl;
            break;

        case GLFW_MOUSE_BUTTON_RIGHT:  // Right mouse button released
            std::cout << "Right mouse button released." << std::endl;
            break;

        case GLFW_MOUSE_BUTTON_MIDDLE:  // Middle mouse button released
            std::cout << "Middle mouse button released." << std::endl;
            break;

        default:  // Any other mouse button not handled pressed 
            std::cout << "Other mouse button released." << std::endl;
            break;
        }
        break;

    default:  // Any other mouse button not handled pressed 
        std::cout << "Unknown mouse action." << std::endl;
        break;
    }

}

// Static scroll callback function
void InputHandler::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    // Handle horizontal scroll (xoffset)
    if (xoffset != 0.0) {
        std::cout << "Horizontal scroll: " << xoffset << std::endl;
    }

    // Handle vertical scroll (yoffset)
    if (yoffset != 0.0) {
        std::cout << "Vertical scroll: " << yoffset << std::endl;
    }
}

// Static cursor position callback function
void InputHandler::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    // Print or handle the current mouse cursor position
    //std::cout << "Cursor position: (" << xpos << ", " << ypos << ")" << std::endl;
}


// Get the current mouse position
void InputHandler::getMousePosition(double& xpos, double& ypos) {
    xpos = m_mouseX;
    ypos = m_mouseY;
}

// Get the scroll offset
void InputHandler::getMouseScroll(double& xoffset, double& yoffset) {
    xoffset = m_scrollXOffset;
    yoffset = m_scrollYOffset;

    // Reset scroll offset after use to avoid repeated action
    m_scrollXOffset = 0;
    m_scrollYOffset = 0;
}
