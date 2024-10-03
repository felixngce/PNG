#pragma once

#include "GraphicsInclude.h"
#include <string>

namespace png {

	struct GLHelper {
		static bool init();
		static void windowConfigInit();
		static void cleanup();


		static GLint width, height;
		static std::string title;
		static GLFWwindow* ptr_window;

		static GLFWwindow* getWindowContext();
	};
}