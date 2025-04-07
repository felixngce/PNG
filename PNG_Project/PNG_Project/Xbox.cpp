
#include <windows.h>
#include <Xinput.h>
#include <iostream>
#include <cmath>

#pragma comment(lib, "Xinput.lib")

// How sensitive the stick movement is
const float SENSITIVITY = 3.0f;

void SimulateMouseClick(DWORD flags) {
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = flags;
    SendInput(1, &input, sizeof(INPUT));
}

void SimulateKeyPress(WORD vk) {
    INPUT input[2] = {};

    // Key down
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = vk;

    // Key up
    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wVk = vk;
    input[1].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(2, input, sizeof(INPUT));
}


void MoveMouseBy(float dx, float dy) {
    POINT p;
    GetCursorPos(&p); // Get current mouse position
    SetCursorPos(p.x + static_cast<int>(dx), p.y - static_cast<int>(dy));
}

void PollControllerAndMoveMouse() {
    XINPUT_STATE state;
    ZeroMemory(&state, sizeof(XINPUT_STATE));
    DWORD result = XInputGetState(0, &state);

    //////////////// Wheel //////////////////
    if (result == ERROR_SUCCESS) {
        WORD buttons = state.Gamepad.wButtons;

        // Left stick movement
        SHORT lx = state.Gamepad.sThumbLX;
        SHORT ly = state.Gamepad.sThumbLY;

        float deadzone = XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE;
        float mag = sqrtf((float)lx * lx + ly * ly);

        if (mag > deadzone) {
            float normX = lx / 32767.0f;
            float normY = ly / 32767.0f;

            MoveMouseBy(normX * SENSITIVITY, normY * SENSITIVITY);
        }
        //////////////// Wheel //////////////////

		///////////////// Scroll Right ////////////////// 
        SHORT rightStickY = state.Gamepad.sThumbRY;

        // Apply deadzone so small movements don't trigger scroll
        const SHORT DEADZONE = XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE;

        if (abs(rightStickY) > DEADZONE) {
            // Scroll amount: scale based on stick strength
            int scrollAmount = (rightStickY / 8192); // tweak for smoothness

            INPUT input = {};
            input.type = INPUT_MOUSE;
            input.mi.dwFlags = MOUSEEVENTF_WHEEL;
            input.mi.mouseData = scrollAmount * WHEEL_DELTA;

            SendInput(1, &input, sizeof(INPUT));

        }
		///////////////// Scroll Right //////////////////

        //////////////// A //////////////////
        static bool prevA = false;
        bool isA = (buttons & XINPUT_GAMEPAD_A) != 0;

        if (isA && !prevA) {
            // A just pressed hold down left click
            SimulateMouseClick(MOUSEEVENTF_LEFTDOWN);
        }
        else if (!isA && prevA) {
            // A just released release left click
            SimulateMouseClick(MOUSEEVENTF_LEFTUP);
        }

        prevA = isA;
        //////////////// A //////////////////

        //////////////// Start //////////////////
        static bool prevStart = false;
        bool isStart = (buttons & XINPUT_GAMEPAD_START) != 0;

        if (isStart && !prevStart) {
            // X just pressed  ESC key down
            INPUT input = {};
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = VK_ESCAPE;
            SendInput(1, &input, sizeof(INPUT));
        }
        else if (!isStart && prevStart) {
            // X just released  ESC key up
            INPUT input = {};
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = VK_ESCAPE;
            input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
        }

        prevStart = isStart;
        //////////////// Start //////////////////


        //////////////// Y //////////////////
        static bool prevY = false;
        bool isY = (buttons & XINPUT_GAMEPAD_Y) != 0;

        if (isY && !prevY) {
            // Y just pressed  W key down
            INPUT input = {};
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = 'W';  // Virtual key for W
            SendInput(1, &input, sizeof(INPUT));
        }
        else if (!isY && prevY) {
            // Y just released  W key up
            INPUT input = {};
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = 'W';
            input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
        }

        prevY = isY;
        //////////////// Y //////////////////

    }
}