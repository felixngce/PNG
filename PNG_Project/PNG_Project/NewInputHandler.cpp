/* Start Header
*****************************************************************/
/*!
\file NewInputHandler.cpp
\author Sherrayne Chloe Tay, 2301525, tay.h@digipen.edu
        
\date 8 Nov 2024
\brief This file contains the declaration of the InputHandler class, which
manages all input events such as keyboard, mouse buttons, scroll, and mouse
movement within a GLFW window.

This file includes functions for initializing input callbacks, converting GLFW
input actions, handling event dispatching, and providing utilities for mouse
position tracking.
#include "Debug.h"
#include "CurrentContext.h"
#include "Engine.h"

Copyright (C) 2024 [Your Organization or Institute].
Reproduction or disclosure of this file or its contents without the
prior written consent of [Your Organization or Institute] is prohibited.
/* End Header
*****************************************************************/
#include "NewInputHandler.h"     // Include custom input handler header
#include "Debug.h"               // Include debug utilities for logging output
#include <GLFW/glfw3.h>          // Include GLFW for window and input handling
#include <typeindex>             // Include for type indexing
#include <iostream>              // Include for console output
#include "engine.h"              // Include main engine header for core functionalities
#include <unordered_map>

// Static member initialization for InputEvents dispatcher
InputEvents::Dispatcher InputHandler::dispatcher;
//png::currentContextType& currentContext = png::currentContextType::getInstance();
// Static member variable definitions
double InputHandler::m_mouseX = 0.0;
double InputHandler::m_mouseY = 0.0;
double InputHandler::m_sceneX = 0.0;
double InputHandler::m_sceneY = 0.0;
bool InputHandler::spawning = false;
bool InputHandler::fade = false;
bool InputHandler::faded = false;
bool InputHandler::spaceIsPressed = false;
bool InputHandler::shiftIsPressed = false;
bool InputHandler::ctrlIsPressed = false;
bool InputHandler::rightctrlIsPressed = false;
bool InputHandler::altIsPressed = false;
bool InputHandler::rightaltIsPressed = false;
bool InputHandler::deleteIsPressed = false;
bool InputHandler::tabIsPressed = false;
bool InputHandler::playTransitionAudio = false;
bool InputHandler::audio5 = false;
bool InputHandler::audio6 = false;
bool InputHandler::audio7 = false;
bool InputHandler::isEntityDragging = false;
bool InputHandler::isCameraDragging = false;
bool InputHandler::isMouseInScene = false;
bool InputHandler::isLMouseReleased = false;
bool InputHandler::deleteCurrEntity = false;
size_t bgmInitialCount{};
size_t sfxInitialCount{};
double InputHandler::mouseDragPressPosx{ 0 };
double InputHandler::mouseDragPressPosy{ 0 };
double InputHandler::mouseDragReleasePosx{ 0 };
double InputHandler::mouseDragReleasePosy{ 0 };
ImVec2 InputHandler::mouseDragOffset{ 0,0 };
ImVec2 InputHandler::mouseScreenPos{ 0,0 };
ImVec2 InputHandler::mousePrevPos{ 0,0 };
ImVec2 InputHandler::mouseScrollOffset{ 0.0f, 0.0f };

bool InputEvents::MouseButtonEvent::leftButtonClicked = false;
bool InputEvents::MouseButtonEvent::rightButtonClicked = false;
bool InputEvents::MouseButtonEvent::midButtonClicked = false;
std::unordered_map<int, bool> InputEvents::KeyEvent::keyClicked;


/**
 * @brief Initializes input callbacks for a GLFW window.
 *
 * @param window Pointer to the GLFW window.
 */
void InputHandler::init(GLFWwindow* window) {
    glfwSetKeyCallback(window, keyCallback);           // Set key callback
    glfwSetMouseButtonCallback(window, mouseButtonCallback);  // Set mouse button callback
    glfwSetScrollCallback(window, scrollCallback);     // Set scroll callback
    glfwSetCursorPosCallback(window, cursorPositionCallback); // Set cursor position callback
    
    
}

// Helper function to convert GLFW action codes to custom Action enum
InputEvents::Action InputHandler::convertGLFWAction(int action) {
    switch (action) {
    case GLFW_PRESS: return InputEvents::Action::PRESS;     // Convert GLFW_PRESS to Action::PRESS
    case GLFW_RELEASE: return InputEvents::Action::RELEASE; // Convert GLFW_RELEASE to Action::RELEASE
    case GLFW_REPEAT: return InputEvents::Action::REPEAT;   // Convert GLFW_REPEAT to Action::REPEAT
    default: return InputEvents::Action::RELEASE;           // Default action if unknown
    }
}

// Key callback function to handle keyboard input
void InputHandler::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)window; (void)scancode; (void)mods; // Avoid unused parameter warnings

    // Convert GLFW action to custom Action enum
    InputEvents::Action customAction = convertGLFWAction(action);

    // Create a KeyEvent with the converted action and key
    InputEvents::KeyEvent event(key, customAction);

    // Dispatch the KeyEvent to all registered listeners
    dispatcher.dispatch(event);
}

// Function to handle key press events for debug logging
void onKeyPress(const InputEvents::Event& event) {
    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event); // Cast event to KeyEvent
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

    std::string keyChar;   // Initialize string for key character
    std::string keyOutput; // Initialize string for key event output

    // Check if the key is a printable character and store it as keyChar
    if ((keyEvent.key > GLFW_KEY_SPACE) && (keyEvent.key <= GLFW_KEY_GRAVE_ACCENT)) {
        keyChar = static_cast<char>(keyEvent.key);
    }
    else {
        // Map special keys to readable names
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
		case GLFW_KEY_DELETE: keyChar = "Delete"; break;
            // Add more special keys as needed
        default: keyChar = "Special Key"; break;
        }
    }

    // Format the key output string
    keyOutput = "Key Event - Key: " + keyChar
        + ", Action: "
        + (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
            keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat");

    // Add key event output to debug
    debug.addOutput(keyOutput);
}

// Static functions for checking key states
bool InputEvents::KeyEvent::isKeyPressed(int key) {
    int state = glfwGetKey(glfwGetCurrentContext(), key);
    /* if (glfwGetKey(glfwGetCurrentContext(), key) == GLFW_PRESS) {
         InputEvents::KeyEvent::isLastKeyPressed = true;
     }*/
    return state == GLFW_PRESS;
}
bool InputEvents::KeyEvent::isKeyRepeated(int key) {
    int state = glfwGetKey(glfwGetCurrentContext(), key);
    return state == GLFW_REPEAT;
}

bool InputEvents::KeyEvent::isKeyReleased(int key) {
    int state = glfwGetKey(glfwGetCurrentContext(), key);
    return state == GLFW_RELEASE;
}

bool InputEvents::KeyEvent::isKeyClicked(int key) {
    if (keyClicked.find(key) == keyClicked.end()) {
        keyClicked[key] = false;
        return false;
    }
    else {
        if (isKeyPressed(key) && !keyClicked[key]) {
            keyClicked[key] = true;
            return true;
        }
        if (isKeyReleased(key) && keyClicked[key]) {
            keyClicked[key] = false;
        }
        return false;
    }
}

// Mouse button callback function
void InputHandler::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    (void)window; (void)mods; // Avoid unused parameter warnings

    // Convert GLFW action to custom Action enum
    InputEvents::Action customAction = convertGLFWAction(action);

    // Create a MouseButtonEvent with the converted action
    InputEvents::MouseButtonEvent event(button, customAction);

    // Dispatch the MouseButtonEvent to all registered listeners
    dispatcher.dispatch(event);
}

// Function to handle mouse button press events for debug logging
void onMouseButtonPress(const InputEvents::Event& event) {
    const auto& mouseEvent = static_cast<const InputEvents::MouseButtonEvent&>(event); // Cast event to MouseButtonEvent
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

    std::string mouseButtonName; // Initialize string for mouse button name
    std::string mouseOutput;     // Initialize string for mouse event output

    // Map mouse buttons to readable names
    switch (mouseEvent.button) {
    case GLFW_MOUSE_BUTTON_LEFT:   mouseButtonName = "Left Button"; break;
    case GLFW_MOUSE_BUTTON_RIGHT:  mouseButtonName = "Right Button"; break;
    case GLFW_MOUSE_BUTTON_MIDDLE: mouseButtonName = "Middle Button"; break;
    default: mouseButtonName = "Unknown Button"; break;
    }

    // Format the mouse output string
    mouseOutput = "Mouse Button Event - Button: " + mouseButtonName
        + ", Action: "
        + (mouseEvent.action == InputEvents::Action::PRESS ? "Press" :
            mouseEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat");

    // Add mouse event output to debug
    debug.addOutput(mouseOutput);
}

bool InputEvents::MouseButtonEvent::isMouseButtonPressed(int button) {
    // Get the state of the specified mouse button
    int state = glfwGetMouseButton(glfwGetCurrentContext(), button);
    return state == GLFW_PRESS;
}

bool InputEvents::MouseButtonEvent::isMouseButtonReleased(int button) {
    // Get the state of the specified mouse button
    int state = glfwGetMouseButton(glfwGetCurrentContext(), button);
    return state == GLFW_RELEASE;
}

bool InputEvents::MouseButtonEvent::isMouseButtonClicked(int button)
{
    switch (button)
    {
    case GLFW_MOUSE_BUTTON_LEFT:
        if (isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT) && !leftButtonClicked) {
            leftButtonClicked = true;
            return true;
        }
        if (isMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT) && leftButtonClicked)
        {
            leftButtonClicked = false;
        }
        return false;
    case GLFW_MOUSE_BUTTON_RIGHT:
        if (isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT) && !rightButtonClicked) {
            rightButtonClicked = true;
            return true;
        }
        if (isMouseButtonReleased(GLFW_MOUSE_BUTTON_RIGHT) && rightButtonClicked)
        {
            rightButtonClicked = false;
        }
        return false;
    case GLFW_MOUSE_BUTTON_MIDDLE :
        if (isMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE) && !midButtonClicked) {
            midButtonClicked = true;
            return true;
        }
        if (isMouseButtonReleased(GLFW_MOUSE_BUTTON_RIGHT) && midButtonClicked)
        {
            midButtonClicked = false;
        }
        return false;
    default: return false;
    }
}

// Scroll callback function for mouse wheel scroll events
void InputHandler::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    (void)window; // Avoid unused parameter warning
    // Create MouseScrollEvent with scroll offsets
    InputEvents::MouseScrollEvent event(xoffset, yoffset);

    // Dispatch the scroll event to all registered listeners
    dispatcher.dispatch(event);
}

// Cursor position callback function to handle mouse movement
void InputHandler::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    (void)window; // Avoid unused parameter warning

    // Update stored mouse position
    m_mouseX = xpos;
    m_mouseY = ypos;

    // Create and dispatch MouseMoveEvent with the current mouse position
    InputEvents::MouseMoveEvent event(xpos, ypos);
    dispatcher.dispatch(event);
}
// Gets mouse position relative to the game screen
// Game screen origin at TOP LEFT, y increases downwards

#ifdef ENABLE_EDITOR



void InputHandler::getMousePosition(double& x, double& y, GLFWwindow* window) {
    (void)window;
    x = m_mouseX;
    y = m_mouseY;
    ImVec2 screenPos = png::engineType::getWindowPosition();

    ImVec2 screenSize = ImGui::GetWindowSize();
    //ImVec2 screenSize = png::engineType::getAvailableSize();

    // Get screen position and size from engine
    //ImVec2 screenPos = png::engineType::getWindowPosition();
    //ImVec2 screenPos = png::currentContextType::getInstance().getEditorContext().getWindowPosition();
    ////ImVec2 screenPos = currentContext.getEditorContext().windowPos;
    //ImVec2 screenSize = png::currentContextType::getInstance().getEditorContext().getAvailableSize();

    // Adjust mouse position to be relative to screen position
    x -= screenPos.x;
    y -= screenPos.y;

    //mouse position will start from 0,0 in the screen.

}
#else

//static Vector2DType getAvailableSize() {
//    return { static_cast<float>(png::GLHelper::width), static_cast<float>(png::GLHelper::height) };
//}

// Game screen origin at TOP LEFT, y increases downwards
void InputHandler::getMousePosition(double& x, double& y, GLFWwindow* window) {
    x = m_mouseX;
    y = m_mouseY;
    glfwGetCursorPos(window, &x, &y);
    //std::cout << "Mouse Position X: " << x << ", Mouse Position Y: " << y << "\n";

    //mouse position will start from 0,0 in the screen.
}

#endif


// Game screen origin at TOP LEFT, y increases downwards
//void InputHandler::getMousePosition(double& x, double& y, GLFWwindow* window) {
//    x = m_mouseX;
//    y = m_mouseY;
//    glfwGetCursorPos(window, &x, &y);
//    Vector2DType screenPos = { static_cast<float>(x), static_cast<float>(y) };
//    //png::engineType::getWindowPosition(window_ptr);
//
////Vector2DType screenSize = GLFWwindow*;
//    Vector2DType screenSize = png::engineType::getAvailableSize();
//
//    // Get screen position and size from engine
//    //Vector2DType screenPos = png::engineType::getWindowPosition();
//    //Vector2DType screenPos = png::currentContextType::getInstance().getEditorContext().getWindowPosition();
//    ////Vector2DType screenPos = currentContext.getEditorContext().windowPos;
//    //Vector2DType screenSize = png::currentContextType::getInstance().getEditorContext().getAvailableSize();
//
//    // Adjust mouse position to be relative to screen position
//    x -= screenPos.x;
//    y -= screenPos.y;
//
//    //mouse position will start from 0,0 in the screen.
//
//}





void InputHandler::getScenePosition(double& x, double& y) {


    x = m_sceneX;
    y = m_sceneY;
}

#ifdef ENABLE_EDITOR
bool InputHandler::isMouseInScreen(ImVec2 screenPos, ImVec2 screenSize) {
    (void)screenPos;
    // Get the current mouse position
    double mousePosx{ 0 };
    double mousePosy{ 0 };
	InputHandler::mousePrevPos = ImVec2(static_cast<float>(m_sceneX),static_cast<float>(m_sceneY));
	//std::cout << "Mouse prev position: " << InputHandler::mousePrevPos.x << " " << InputHandler::mousePrevPos.y << std::endl;
    InputHandler::getMousePosition(mousePosx, mousePosy);
	//std::cout << "Mouse Position X: " << mousePosx << ", Mouse Position Y: " << mousePosy << "\n";
    //std::cout << " Scene Mouse Update \n";

	//=======================================TRANSFORM MOUSE POSITION TO SCENE POSITION=======================================
    m_sceneX = mousePosx / screenSize.x * png::GLHelper::width;
    m_sceneY = png::GLHelper::height - (mousePosy / screenSize.y * png::GLHelper::height);
    //=======================================TRANSFORM MOUSE POSITION TO SCENE POSITION=======================================
	//std::cout << "Scene Mouse Position X: " << m_sceneX << ", Scene Mouse Position Y: " << m_sceneY << "\n";
    //std::cout << "\n";
    // Check if the mouse is inside the image area
    // windowPos is bottomleft
    //isMouseInScene = (mousePosx + screenPos.x >= screenPos.x && mousePosx + screenPos.x <= screenPos.x + screenSize.x &&
    //    mousePosy + screenPos.y  <= screenPos.y && mousePosy + screenPos.y  >= screenPos.y - screenSize.y);

	isMouseInScene = (m_sceneX >= 0 && m_sceneX <= png::GLHelper::width &&
		m_sceneY >= 0 && m_sceneY <= png::GLHelper::height);

	return isMouseInScene;
}

#else
bool InputHandler::isMouseInScreen(GLFWwindow* window) {
    double mousePosx{ 0 };
    double mousePosy{ 0 };
    InputHandler::getMousePosition(mousePosx, mousePosy, window);
    m_sceneX = mousePosx;
    m_sceneY = mousePosy;
    return true;
}
#endif

// Listener function for MouseMoveEvent for custom behavior
void onMouseMove(const InputEvents::Event& event) {
    //const auto& moveEvent = static_cast<const InputEvents::MouseMoveEvent&>(event);
    (void)event;
    /*pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();

        std::string mousePositionOutput;
        mousePositionOutput = "Current mouse Position: (" + std::to_string(moveEvent.getX())
            + ", " + std::to_string(moveEvent.getY()) + ")" + "\n";
        debug.addOutput(mousePositionOutput);*/

}

// Function to register a listener for a specific event type in Dispatcher
void InputEvents::Dispatcher::registerListener(const std::type_index& eventType, EventCallback callback,...) {
    listeners[eventType].push_back(std::move(callback)); // Add listener to event type
}

// Function to dispatch events to registered listeners
void InputEvents::Dispatcher::dispatch(const Event& event) {
    auto it = listeners.find(typeid(event)); // Find listeners for event type
    if (it != listeners.end()) {
        for (auto& callback : it->second) { // Call each registered listener for the event
            callback(event);
        }
    }
}

// Function to handle spawning objects on specific key press
void onObjectSpawn(const InputEvents::Event& event) {
    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event); // Cast event to KeyEvent
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

    std::string keyChar;              // Initialize string for key character
    std::string objectSpawnOutput;    // Initialize string for spawn event output

    // Check if key 'B' is pressed and enable spawning
    if (keyEvent.key == GLFW_KEY_B) {
        InputHandler::spawning = true;
        keyChar = static_cast<char>(keyEvent.key);
        objectSpawnOutput = "Object Spawn - Key: " + keyChar
            + ", Action: "
            + (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
                keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat")
            + ", Objects Spawning = " + std::to_string(InputHandler::spawning);
        debug.addOutput(objectSpawnOutput);
    }

}


void onCurrEntityDel(const InputEvents::Event& event) {
	const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event); // Cast event to KeyEvent
	pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

	std::string keyChar;              // Initialize string for key character
	std::string objectSpawnOutput;    // Initialize string for spawn event output

	// Check if key 'B' is pressed and enable spawning
	if (keyEvent.key == GLFW_KEY_DELETE && keyEvent.action == InputEvents::Action::PRESS) {
		//InputHandler::spawning = true;
        InputHandler::deleteCurrEntity = true;
		keyChar = static_cast<char>(keyEvent.key);
		objectSpawnOutput = "Object Delete - Key: " + keyChar
			+ ", Action: "
			+ (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
				keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat");
		debug.addOutput(objectSpawnOutput);
	}
	else if (keyEvent.key == GLFW_KEY_DELETE && keyEvent.action == InputEvents::Action::RELEASE) {
		InputHandler::deleteCurrEntity = false;
	}

}

void onScroll(const InputEvents::Event& event) {
    const auto& scrollEvent = static_cast<const InputEvents::MouseScrollEvent&>(event);
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
    std::string scrollOutput;
    // Use debug to output the scroll offsets (xoffset and yoffset)
    scrollOutput = "Scroll Event - X Offset: " + std::to_string(scrollEvent.xoffset)
                 + ", Scroll Event - Y Offset: " + std::to_string(scrollEvent.yoffset);
    InputHandler::mouseScrollOffset.x = static_cast<float>(scrollEvent.xoffset);
    InputHandler::mouseScrollOffset.x = static_cast<float>(scrollEvent.yoffset);
    debug.addOutput(scrollOutput);
 }

// For selecting entity
void onLMouseReleaseSelectingEntity(const InputEvents::Event& event) {
    if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseButtonEvent*>(&event)) {
		if (mouseEvent->action == InputEvents::Action::RELEASE) {
            if (InputHandler::isMouseInScene) {
                InputHandler::isLMouseReleased = true;
                //InputHandler::isEntityDragging = true;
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
                //InputHandler::isEntityDragging = true;  // Start dragging


                // Use debug to output the scroll offsets (xoffset and yoffset)
                dragOutput = "Dragging is: " + std::to_string(InputHandler::isEntityDragging) + "Mouse Position X: " + std::to_string(InputHandler::mouseDragPressPosx)
                    + ", Mouse Position Y: " + std::to_string(InputHandler::mouseDragPressPosy);
                debug.addOutput(dragOutput);


                /*std::cout << "Dragging is: " << std::to_string(InputHandler::isDragging) << "Mouse Position X: " << std::to_string(mouseDragPressPosx)
                    + ", Mouse Position Y: " << std::to_string(mouseDragPressPosy);*/

}
            //
            else if (mouseEvent->action == InputEvents::Action::RELEASE) {
                //InputHandler::isEntityDragging = false; // Stop dragging
                InputHandler::getScenePosition(InputHandler::mouseDragReleasePosx, InputHandler::mouseDragReleasePosy);

                dragOutput = "Dragging is: " + std::to_string(InputHandler::isEntityDragging) + "Mouse Position X: " + std::to_string(InputHandler::mouseDragReleasePosx)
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

    // Add scroll event output to debug
    //debug.addOutput(scrollOutput);
}

// Function to handle audio key presses
void audioKeyPress(const InputEvents::Event& event) {
    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event); // Cast event to KeyEvent
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

    std::string output; // Initialize string for audio output

    // Handle specific keys for audio control
    if (keyEvent.key == GLFW_KEY_5) {
        InputHandler::audio5 = true;  // Set audio5 flag to true
        std::cout << "5 is pressed";  // Print to console
        output = "MUSIC";             // Set output message for audio
        debug.addOutput(output);       // Add to debug output
    }
    if (keyEvent.key == GLFW_KEY_6) {
        InputHandler::audio6 = true;  // Set audio6 flag to true
        std::cout << "6 is pressed";  // Print to console
        output = "SFX";               // Set output message for audio
        debug.addOutput(output);       // Add to debug output
    }
    if (keyEvent.key == GLFW_KEY_7) {
        InputHandler::audio7 = true;  // Set audio7 flag to true
        std::cout << "7 is pressed";  // Print to console
        output = "MUTE";              // Set output message for audio
        debug.addOutput(output);       // Add to debug output
    }

}





