#include "InputHandler.h"
#include <iostream>

// Constructor
InputHandler::InputHandler(GLFWwindow* window)
    : m_window(window), m_mouseX(0.0), m_mouseY(0.0) {
    // Initialize mouse button states
    for (int i = 0; i <= GLFW_MOUSE_BUTTON_LAST; ++i) {
        m_currentMouseButtons[i] = false;
        m_previousMouseButtons[i] = false;
    }

    // Initialize key states
    for (int i = 0; i <= GLFW_KEY_LAST; ++i) {
        m_currentKeys[i] = false;
        m_previousKeys[i] = false;
    }
}

// Update input state (called each frame)
void InputHandler::update() {
    // Update mouse button states for the current frame
    for (int i = 0; i <= GLFW_MOUSE_BUTTON_LAST; ++i) {
        m_previousMouseButtons[i] = m_currentMouseButtons[i];
        m_currentMouseButtons[i] = glfwGetMouseButton(m_window, i) == GLFW_PRESS;
    }

    // Update key states for the current frame
    for (int i = 0; i <= GLFW_KEY_LAST; ++i) {
        m_previousKeys[i] = m_currentKeys[i];
        m_currentKeys[i] = glfwGetKey(m_window, i) == GLFW_PRESS;
    }

    // Update mouse position
    glfwGetCursorPos(m_window, &m_mouseX, &m_mouseY);
}

// Check if a key is currently held down
bool InputHandler::isKeyPressed(int key) {
    return m_currentKeys[key];
}

// Check if a key was just pressed (triggered this frame)
bool InputHandler::isKeyTriggered(int key) {
    return m_currentKeys[key] && !m_previousKeys[key];
}

// Check if a key was just released (this frame)
bool InputHandler::isKeyReleased(int key) {
    return !m_currentKeys[key] && m_previousKeys[key];
}

// Check if a mouse button is held down
bool InputHandler::isMouseButtonPressed(int button) {
    return m_currentMouseButtons[button];
}

// Check if a mouse button was clicked (triggered this frame)
bool InputHandler::isMouseTriggered(int button) {
    return m_currentMouseButtons[button] && !m_previousMouseButtons[button];
}

// Check if a mouse button was released this frame
bool InputHandler::isMouseReleased(int button) {
    return !m_currentMouseButtons[button] && m_previousMouseButtons[button];
}

// Get the current mouse position
void InputHandler::getMousePosition(double& x, double& y) {
    x = m_mouseX;
    y = m_mouseY;
}
