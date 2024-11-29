/* Start Header
*****************************************************************/
/*!
\file NewInputHandler.cpp
\author Sherrayne Chole Tay, 2301525, tay.h@digipen.edu
        
\date 8 Nov 2024
\brief This file contains the declaration of the InputHandler class, which
manages all input events such as keyboard, mouse buttons, scroll, and mouse
movement within a GLFW window.

This file includes functions for initializing input callbacks, converting GLFW
input actions, handling event dispatching, and providing utilities for mouse
position tracking.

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

// Static member initialization for InputEvents dispatcher
InputEvents::Dispatcher InputHandler::dispatcher;

// Static member variable definitions for mouse position and control flags
double InputHandler::m_mouseX = 0.0;  // Initialize mouse X position to 0
double InputHandler::m_mouseY = 0.0;  // Initialize mouse Y position to 0
bool InputHandler::spawning = false;  // Initialize object spawning state to false
bool InputHandler::audio5 = false;    // Initialize audio flag for key 5 to false
bool InputHandler::audio6 = false;    // Initialize audio flag for key 6 to false
bool InputHandler::audio7 = false;    // Initialize audio flag for key 7 to false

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

// Function to get the current mouse position relative to screen
void InputHandler::getMousePosition(double& x, double& y) {
    x = m_mouseX; // Assign current mouse X position
    y = m_mouseY; // Assign current mouse Y position

    // Get screen position and size from engine
    //ImVec2 screenPos = png::engineType::getWindowPosition();
    ImVec2 screenPos = png::currentContextType::getInstance().getEditorContext().getWindowPosition();
    //ImVec2 screenSize = png::engineType::getAvailableSize();
    ImVec2 screenSize = png::currentContextType::getInstance().getEditorContext().getAvailableSize();

    // Adjust mouse position to be relative to screen position
    x -= screenPos.x;
    y -= screenPos.y;
}

// Function to check if the mouse is within specified screen area
void InputHandler::isMouseInScreen(ImVec2 screenPos, ImVec2 screenSize) {
    double mousePosx, mousePosy; // Variables to hold mouse position
    InputHandler::getMousePosition(mousePosx, mousePosy); // Get current mouse position

    // Determine if mouse is within screen area
    bool isMouseInside = (mousePosx + screenPos.x >= screenPos.x && mousePosx + screenPos.x <= screenPos.x + screenSize.x &&
        mousePosy + screenPos.y <= screenPos.y && mousePosy + screenPos.y >= screenPos.y - screenSize.y);

    // If inside, log the mouse position
    if (isMouseInside) {
        pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput();
        std::string mousePositionOutput = "Current mouse Position: (" + std::to_string(mousePosx)
            + ", " + std::to_string(mousePosy) + ")";
        debug.addOutput(mousePositionOutput);
    }
}

// Listener function for MouseMoveEvent for custom behavior
void onMouseMove(const InputEvents::Event& event) {
    const auto& moveEvent = static_cast<const InputEvents::MouseMoveEvent&>(event); // Cast event to MouseMoveEvent
}

// Function to register a listener for a specific event type in Dispatcher
void InputEvents::Dispatcher::registerListener(const std::type_index& eventType, EventCallback callback) {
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
        InputHandler::spawning = true;  // Set spawning to true
        keyChar = static_cast<char>(keyEvent.key);
        objectSpawnOutput = "Object Spawn - Key: " + keyChar
            + ", Action: "
            + (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
                keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat")
            + ", Objects Spawning = " + std::to_string(InputHandler::spawning);
        debug.addOutput(objectSpawnOutput);
    }
}

// Function to handle scroll events for debugging output
void onScroll(const InputEvents::Event& event) {
    const auto& scrollEvent = static_cast<const InputEvents::MouseScrollEvent&>(event); // Cast event to MouseScrollEvent
    pngDebug::InitOutput& debug = pngDebug::InitOutput::getOutput(); // Get debug output instance

    // Format the scroll output string
    std::string scrollOutput = "Scroll Event - X Offset: " + std::to_string(scrollEvent.xoffset)
        + ", Scroll Event - Y Offset: " + std::to_string(scrollEvent.yoffset);

    // Add scroll event output to debug
    debug.addOutput(scrollOutput);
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
