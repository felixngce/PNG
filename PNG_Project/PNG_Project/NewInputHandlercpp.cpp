#include "NewInputHandler.h"
#include <GLFW/glfw3.h>
#include <typeindex>
#include <iostream>

// Static member initialization
InputEvents::Dispatcher InputHandler::dispatcher;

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
    std::cout << "Key Event - Key: " << keyEvent.key
        << ", Action: "
        << (keyEvent.action == InputEvents::Action::PRESS ? "Press" :
            keyEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat")
        << std::endl;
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
    std::cout << "Mouse Button Event - Button: " << mouseEvent.button
        << ", Action: " << (mouseEvent.action == InputEvents::Action::PRESS ? "Press" :
            mouseEvent.action == InputEvents::Action::RELEASE ? "Release" : "Repeat")
        << std::endl;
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
    InputEvents::MouseMoveEvent event(xpos, ypos);
    dispatcher.dispatch(event);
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



