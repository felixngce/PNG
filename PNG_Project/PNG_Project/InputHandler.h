#pragma once

#ifndef INPUT_HANDLER_HPP
#define INPUT_HANDLER_HPP

#include <GLFW/glfw3.h>

class InputHandler {
public:
    // Constructor to initialize the InputHandler with the GLFW window
    InputHandler(GLFWwindow* window);

    // Function to update input state each frame
    void update();

    // Getter functions for keyboard and mouse inputs
    bool isKeyPressed(int key);        // Held down
    bool isKeyTriggered(int key);      // Pressed down this frame
    bool isKeyReleased(int key);       // Released this frame

    // Mouse button states
    bool isMouseButtonPressed(int button);  // Held down
    bool isMouseTriggered(int button);      // Clicked (pressed down in this frame)
    bool isMouseReleased(int button);       // Let go (released in this frame)
    void getMousePosition(double& x, double& y);

private:
    GLFWwindow* m_window;   // The GLFW window we're working with
    double m_mouseX, m_mouseY;  // Mouse position

    // Store current and previous states of mouse buttons and keys
    bool m_currentMouseButtons[GLFW_MOUSE_BUTTON_LAST + 1];
    bool m_previousMouseButtons[GLFW_MOUSE_BUTTON_LAST + 1];
    bool m_currentKeys[GLFW_KEY_LAST + 1];
    bool m_previousKeys[GLFW_KEY_LAST + 1];
};

#endif // INPUT_HANDLER_HPP
