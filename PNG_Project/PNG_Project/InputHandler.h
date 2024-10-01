#pragma once

#ifndef INPUT_HANDLER_HPP
#define INPUT_HANDLER_HPP

#include <GLFW/glfw3.h>
#include <unordered_map>
/*************************************************************************************************************
 * @class InputHandler
 * @brief Manages input events like keyboard, mouse buttons, scrolling, and cursor movement for a GLFW window.
 *************************************************************************************************************/
class InputHandler {
public:

    static InputHandler& getInstance() { static InputHandler inputHandler; return inputHandler; }

    /*********************************************************************************
     * @brief Constructor to initialize the InputHandler with the GLFW window.
     * @param window Pointer to the GLFW window.
     *********************************************************************************/
    void init(GLFWwindow* window);
    
    //InputHandler(GLFWwindow* window);

     /*********************************************************************************
     * @brief Static callback function to handle key events.
     *
     * @param window Pointer to the GLFW window where the event occurred.
     * @param key The key code of the key that was pressed, released, or repeated.
     * @param scancode Platform-specific scancode of the key.
     * @param action The type of key action (GLFW_PRESS, GLFW_RELEASE, GLFW_REPEAT).
     * @param mods Modifier keys that were held during the key press (Shift, Control, Alt).
     *********************************************************************************/
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    
    /**********************************************************************************
     * @brief Static callback function to handle mouse button events.
     *
     * @param window Pointer to the GLFW window where the event occurred.
     * @param button The mouse button that was pressed or released (GLFW_MOUSE_BUTTON_LEFT, etc.).
     * @param action The type of action (GLFW_PRESS or GLFW_RELEASE).
     * @param mods Modifier keys that were held during the mouse button event.
     *********************************************************************************/
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    
    /**********************************************************************************
     * @brief Static callback function to handle scroll events.
     *
     * @param window Pointer to the GLFW window where the event occurred.
     * @param xoffset The horizontal scroll offset.
     * @param yoffset The vertical scroll offset.
     *********************************************************************************/
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    
    /*********************************************************************************
     * @brief Static callback function to handle cursor position events (mouse movement).
     *
     * @param window Pointer to the GLFW window where the event occurred.
     * @param xpos The new X position of the cursor in the window.
     * @param ypos The new Y position of the cursor in the window.
     *********************************************************************************/
    static void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);

    // Mouse-related getters
    /**********************************************************************************
     * @brief Gets the current mouse position.
     *
     * @param xpos Reference to a double where the X position of the cursor will be stored.
     * @param ypos Reference to a double where the Y position of the cursor will be stored.
     *********************************************************************************/
    static void getMousePosition(double& xpos, double& ypos);

    /**********************************************************************************
     * @brief Gets the most recent scroll values.
     *
     * @param xoffset Reference to a double where the horizontal scroll offset will be stored.
     * @param yoffset Reference to a double where the vertical scroll offset will be stored.
     *********************************************************************************/
    static void getMouseScroll(double& xoffset, double& yoffset);


    bool isKeyPressed(int key)const;

	void setKeyPressed(int key, bool isPressed);

private:


    GLFWwindow* m_window;   // The GLFW window we're working with

	static std::unordered_map<int, bool> keyStates;   // The current state of each key (pressed or not).


    static double m_mouseX, m_mouseY;   // The current X / Y position of the mouse cursor in the window.
    static double m_scrollXOffset, m_scrollYOffset;   // The most recent horizontal / vertical scroll offset.
};

#endif // INPUT_HANDLER_HPP
