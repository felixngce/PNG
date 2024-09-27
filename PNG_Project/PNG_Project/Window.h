#pragma once

#include "GraphicsInclude.h"
#include <string>

struct GLHelper {
	static bool init(GLint width, GLint height, std::string title);
	static void cleanup();


	static GLint width, height;
	static std::string title;
	static GLFWwindow* ptr_window;

	static GLFWwindow* getWindowContext();
};