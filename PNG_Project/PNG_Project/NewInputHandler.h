/* Start Header
*****************************************************************/
/*!
\file   NewInputHandler.h
\author Sherrayne Chloe Tay, 2301525, tay.h@digipen.edu
\date   8 Nov 2024

\brief  This file contains the declaration of the InputHandler class, which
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
#pragma once

#include <unordered_map>
#include <functional>
#include <vector>
#include <memory>
#include <typeindex>
#include "ImGui/imgui.h"


// Forward declare GLFW
struct GLFWwindow;

namespace InputEvents {
    // Enum for different types of actions
    enum class Action {
        PRESS,
        RELEASE,
        REPEAT
    };

    // Base Event class
    class Event {
    public:
        virtual ~Event() = default;
    };

    // Specific event classes inheriting from Event
    class KeyEvent : public Event {
    public:
        int key;
        Action action;
        static bool isKeyPressed(int key);
        static bool isKeyRepeated(int key);
        static bool isKeyReleased(int key);
        static bool isKeyClicked(int key);
        //std::deque<KeyEvent> keyEvents;
        KeyEvent(int key, Action action) : key(key), action(action) {

        }
    private:
        static std::unordered_map<int, bool> keyClicked;
    };

    class MouseButtonEvent : public Event {
    public:
        int button;
        Action action;
        static bool isMouseButtonPressed(int button);
        static bool isMouseButtonReleased(int button);
        static bool isMouseButtonClicked(int button);
        MouseButtonEvent(int button, Action action) : button(button), action(action){}
    private:
        static bool leftButtonClicked;
        static bool rightButtonClicked;
        static bool midButtonClicked;
    };

    class MouseScrollEvent : public Event {
    public:
        double xoffset;
        double yoffset;
        MouseScrollEvent(double x, double y) : xoffset(x), yoffset(y) {}
    };

    class MouseMoveEvent : public Event {
    public:
        double xpos;
        double ypos;
        MouseMoveEvent(double x, double y) : xpos(x), ypos(y) {}

        // Getter methods for x and y
        double getX() const { return xpos; }
        double getY() const { return ypos; }
    };

    // Dispatcher class
    class Dispatcher {
    public:
        using EventCallback = std::function<void(const Event&)>;

        void registerListener(const std::type_index& eventType, EventCallback callback, ...);
        void dispatch(const Event& event);

    private:
        std::unordered_map<std::type_index, std::vector<EventCallback>> listeners;
    };



}  // namespace Events

// InputHandler class
class InputHandler {
public:
    static void init(GLFWwindow* window);
    static InputEvents::Dispatcher dispatcher;
    // Function to get the current mouse position

    static bool spawning;
    static bool fade;
    static bool faded;
    static bool spaceIsPressed;
    static bool shiftIsPressed;
    static bool ctrlIsPressed;
    static bool rightctrlIsPressed;
    static bool altIsPressed;
    static bool rightaltIsPressed;
    static bool deleteIsPressed;
    static bool tabIsPressed;
    static bool playTransitionAudio;
    static bool audio5;
    static bool audio6;
    static bool audio7;
    static bool isEntityDragging;
	static bool isCameraDragging;
    static bool isLMouseReleased;
	static bool deleteCurrEntity;
    static bool isMouseInScene;
    static size_t sfxInitialCount;
    static size_t bgmInitialCount;
    static double mouseDragPressPosx;
    static double mouseDragPressPosy;
    static double mouseDragReleasePosx;
    static double mouseDragReleasePosy;
    static ImVec2 mouseDragOffset;
    static ImVec2 mousePrevPos;
    static ImVec2 mouseScreenPos;
    static ImVec2 mouseScrollOffset;
#ifdef ENABLE_EDITOR
    static void getMousePosition(double& x, double& y, GLFWwindow* window = nullptr);
    static bool isMouseInScreen(ImVec2 screenPos, ImVec2 screenSize);


#else
    static void getMousePosition(double& x, double& y, GLFWwindow* window);
    static bool isMouseInScreen(GLFWwindow* window);
#endif
    static void getScenePosition(double& x, double& y);

private:
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static InputEvents::Action convertGLFWAction(int action);  // Helper function to convert action
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
    // Static variables to store the current mouse position
    static double m_mouseX;
    static double m_mouseY;
    static double m_sceneX;
    static double m_sceneY;
};

void onMouseButtonPress(const InputEvents::Event& event);
void onKeyPress(const InputEvents::Event& event);
void onMouseMove(const InputEvents::Event& event);
void onObjectSpawn(const InputEvents::Event& event);
void onCurrEntityDel(const InputEvents::Event& event);
void onLMouseReleaseSelectingEntity(const InputEvents::Event& event);
void onScroll(const InputEvents::Event& event);
void onDragAndDrop(const InputEvents::Event& event);
void audioKeyPress(const InputEvents::Event& event);

