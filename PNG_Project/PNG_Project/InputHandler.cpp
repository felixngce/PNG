#include "InputHandler.h"
#include "Debug.h"
#include <iostream>
// Static member initialization
double InputHandler::m_mouseX = 0.0;
double InputHandler::m_mouseY = 0.0;

double InputHandler::m_scrollXOffset = 0.0;
double InputHandler::m_scrollYOffset = 0.0;

bool InputHandler::m_isLeftButtonPressed = false;

// Constructor
InputHandler::InputHandler(GLFWwindow* window) : m_window(window){
    // Mark the window parameter as unused to silence the warning
    (void)window; 

    // Set the key callback to handle keyboard events
    glfwSetKeyCallback(window, keyCallback);

    // Set the mouse button callback to handle mouse button events
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    // Set the scroll callback to handle scroll events
    glfwSetScrollCallback(window, scrollCallback);

    // Set the cursor position callback to handle mouse movement events
    glfwSetCursorPosCallback(window, cursorPositionCallback);
}


// Static key callback function
void InputHandler::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    //std::vector<std::string> pngDebug::myInitOutput::initString;  // Attribute (vector of strings variable)
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

    std::string output;
    // Check if the key is a printable character (between space and grave accent)
    if ((key > GLFW_KEY_SPACE) && (key <= GLFW_KEY_GRAVE_ACCENT)) {
        // Switch based on the action (press, release, repeat)
        switch (action) {
        case GLFW_PRESS:
            // If key is pressed, print its character value
            //std::cout << "Key pressed: " << static_cast<char>(key) << std::endl;
            output = "Key pressed: " + static_cast<char>(key);
            debug.addOutput(output);
            //pngDebug::initString;
                //.push_back(output);
                //addInitString(output);
            break;

        case GLFW_RELEASE:
            // If key is released, print its character value
            //std::cout << "Key released: " << static_cast<char>(key) << std::endl;
            output = "Key released: ";
            output += static_cast<char>(key);
            output += "\n";
            debug.addOutput(output);
            break;

        case GLFW_REPEAT:
            // If key is held down (repeat event), print its character value
            //std::cout << "Key repeated: " << static_cast<char>(key) << std::endl;
            output = "Key repeated: ";
            output += static_cast<char>(key);
            output += "\n";
            debug.addOutput(output);
            break;

        default:
            // If the action is unrecognized, print an "Unknown action" message
            //std::cout << "Unknown action" << std::endl;
            output = "Unknown action\n";
            debug.addOutput(output);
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
                //std::cout << "Escape key pressed" << std::endl;
                output = "Escape key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                //std::cout << "Escape key released" << std::endl;
                output = "Escape key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                //std::cout << "Escape key repeated" << std::endl;
                output = "Escape key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_ENTER:
            // Handle Enter key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                output = "Enter key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                //std::cout << "Enter key released" << std::endl;

                output = "Escape key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:

                output = "Escape key repeated";
                debug.addOutput(output);
                //std::cout << "Enter key repeated" << std::endl;
                break;
            }
            break;

        case GLFW_KEY_SPACE:
            // Handle Space key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                //std::cout << "Space key pressed" << std::endl;

                output = "Space key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                //std::cout << "Space key released" << std::endl;

                output = "Space key pressed";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                //std::cout << "Space key repeated" << std::endl;

                output = "Space key pressed";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_RIGHT:
            // Handle Right arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                //std::cout << "Right arrow key pressed" << std::endl;
                output = "Right arrow key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                output = "Right arrow key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                output = "Right arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_LEFT:
            // Handle Left arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                //std::cout << "Left arrow key pressed" << std::endl;

                output = "Left arrow key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:

                output = "Left arrow key released";
                debug.addOutput(output);
                //std::cout << "Left arrow key released" << std::endl;
                break;
            case GLFW_REPEAT:
                //std::cout << "Left arrow key repeated" << std::endl;

                output = "Left arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_UP:
            // Handle Up arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                output = "Up arrow key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                //std::cout << "Up arrow key released" << std::endl;
                output = "Up arrow key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                output = "Up arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_DOWN:
            // Handle Down arrow key based on the action (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                output = "Down arrow key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                output = "Down arrow key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                output = "Down arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_LEFT_SHIFT:
        case GLFW_KEY_RIGHT_SHIFT:
            // Handle Shift key (both left and right) based on the (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                output = "Shift key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                output = "Shift arrow key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                output = "Shift arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_LEFT_CONTROL:
        case GLFW_KEY_RIGHT_CONTROL:
            // Handle Control key (both left and right) based on the (press, release, repeat)
            switch (action) {
            case GLFW_PRESS:
                output = "Control key pressed";
                debug.addOutput(output);
                break;
            case GLFW_RELEASE:
                output = "Control arrow key released";
                debug.addOutput(output);
                break;
            case GLFW_REPEAT:
                output = "Control arrow key repeated";
                debug.addOutput(output);
                break;
            }
            break;

        case GLFW_KEY_LEFT_ALT:
        case GLFW_KEY_RIGHT_ALT:
            // Handle Alt key (both left and right) based on the action(press, release, repeat)
            switch (action) {
                case GLFW_PRESS:
                    output = "Alt key pressed";
                    debug.addOutput(output);
                    break;
                case GLFW_RELEASE:
                    output = "Alt arrow key released";
                    debug.addOutput(output);
                    break;
                case GLFW_REPEAT:
                    output = "Alt arrow key repeated";
                    debug.addOutput(output);
                    break;
                }
            break;

        default:
            // If the key is not specifically handled, print its key code
            //std::cout << "Other key pressed: " << key << std::endl;
            output = "Other key pressed: ";
            output += static_cast<char>(key);
            output += "\n";
            debug.addOutput(output);
            break;
        }
    }

}

// Static mouse button callback function
void InputHandler::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    // Switch based on the action (either GLFW_PRESS or GLFW_RELEASE)
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    std::string output;
    switch (action) {
     // Case where a mouse button is pressed
    case GLFW_PRESS:  
        // Switch based on which mouse button was pressed
        switch (button) {

        case GLFW_MOUSE_BUTTON_LEFT:  // Left mouse button pressed
            m_isLeftButtonPressed = true;
            output = "Left mouse button pressed.";
            debug.addOutput(output);
            break;

        case GLFW_MOUSE_BUTTON_RIGHT:  // Right mouse button pressed
            output = "Right mouse button pressed.";
            debug.addOutput(output);
            break;

        case GLFW_MOUSE_BUTTON_MIDDLE:  // Middle mouse button pressed
            output = "Middle mouse button pressed.";
            debug.addOutput(output);
            break;

        default:  // Any other mouse button not handled pressed 
            output = "Other mouse button pressed.";
            debug.addOutput(output);
            break;
        }
        break;

    // Case where a mouse button is released
    case GLFW_RELEASE:  
        // Switch based on which mouse button was released
        switch (button) {

        case GLFW_MOUSE_BUTTON_LEFT:  // Left mouse button released
            m_isLeftButtonPressed = false;
            output = "Left mouse button released.";
            debug.addOutput(output);
            break;

        case GLFW_MOUSE_BUTTON_RIGHT:  // Right mouse button released
            output = "Right mouse button released.";
            debug.addOutput(output);
            break;

        case GLFW_MOUSE_BUTTON_MIDDLE:  // Middle mouse button released
            //std::cout << "Middle mouse button released." << std::endl;
            output = "Middle mouse button released.";
            debug.addOutput(output);
            break;

        default:  // Any other mouse button not handled pressed 
            output = "Other mouse button released.";
            debug.addOutput(output);
            break;
        }
        break;

    default:  // Any other mouse button not handled pressed 
        //std::cout << "Unknown mouse action." << std::endl;
        output = "Unknown mouse action.";
        debug.addOutput(output);
        break;
    }

}

// Static scroll callback function
void InputHandler::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    // Handle horizontal scroll (xoffset)
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    std::string output;
    if (xoffset != 0.0) {
        //std::cout << "Horizontal scroll: " << xoffset << std::endl;
        output = "Horizontal scroll: ";
        output += std::to_string(xoffset);
        output += "\n";
        debug.addOutput(output);
    }

    // Handle vertical scroll (yoffset)
    if (yoffset != 0.0) {
        //std::cout << "Vertical scroll: " << yoffset << std::endl;
        output = "Vertical scroll: ";
        output += std::to_string(yoffset);
        output += "\n";
        debug.addOutput(output);
    }
}

// Static cursor position callback function
void InputHandler::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    std::string output;
    // Print or handle the current mouse cursor position
    //std::cout << "Cursor position: (" << xpos << ", " << ypos << ")" << std::endl;
    output = "Cursor position: (";
    output += std::to_string(xpos)+ "," + std::to_string(xpos) + ")";
    debug.addOutput(output);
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

// Function to check if the left mouse button is pressed
bool InputHandler::isMouseLeftButtonPressed() {
    return m_isLeftButtonPressed;
}
