
#include <windows.h>
#include <Xinput.h>
#include <iostream>
#include <cmath>

#pragma comment(lib, "Xinput.lib")

// How sensitive the stick movement is
const float SENSITIVITY = 5.0f;

bool prevA = false;
bool prevB = false;


void SimulateMouseClick(DWORD flags) {
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = flags;
    SendInput(1, &input, sizeof(INPUT));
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



    if (result == ERROR_SUCCESS) {
        WORD buttons = state.Gamepad.wButtons;

        if (buttons & XINPUT_GAMEPAD_A) {
            std::cout << "A pressed!\n";
        }
        if (buttons & XINPUT_GAMEPAD_B) {
            std::cout << "B pressed!\n";
        }
        if (buttons & XINPUT_GAMEPAD_X) {
            std::cout << "X pressed!\n";
        }
        if (buttons & XINPUT_GAMEPAD_Y) {
            std::cout << "Y pressed!\n";
        }

        // Left stick movement
        SHORT lx = state.Gamepad.sThumbLX;
        SHORT ly = state.Gamepad.sThumbLY;

        float deadzone = XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE;
        float mag = sqrtf(lx * lx + ly * ly);

        if (mag > deadzone) {
            float normX = lx / 32767.0f;
            float normY = ly / 32767.0f;

            MoveMouseBy(normX * SENSITIVITY, normY * SENSITIVITY);
        }

        bool isA = (buttons & XINPUT_GAMEPAD_A) != 0;
        bool isB = (buttons & XINPUT_GAMEPAD_B) != 0;

        // Detect "just pressed" for A
        if (isA && !prevA) {
            SimulateMouseClick(MOUSEEVENTF_LEFTDOWN);
            SimulateMouseClick(MOUSEEVENTF_LEFTUP);
        }

        // Detect "just pressed" for B
        if (isB && !prevB) {
            SimulateMouseClick(MOUSEEVENTF_RIGHTDOWN);
            SimulateMouseClick(MOUSEEVENTF_RIGHTUP);
        }

        // Save current state for next frame
        prevA = isA;
        prevB = isB;

    }
}