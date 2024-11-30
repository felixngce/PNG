#pragma once
/*!************************************************************************
\file   Window.h
\author PehJunWei Gabriel, peh.j, 2301454
\par    peh.j@digipen.edu
\date   04/10/2024

\brief
This file declares the GLHelper struct, which provides static functions
and members for initializing, configuring, and cleaning up an OpenGL window
using GLFW.

The functions consist of:
- init(): Initializes the GLFW window and sets up the OpenGL context.
- windowConfigInit(): Reads the window configuration (width, height, title) from a file.
- cleanup(): Cleans up and terminates the GLFW window.
- getWindowContext(): Returns the current GLFW window context.

**************************************************************************/

#include "GraphicsInclude.h"
#include <string>
#include "NewInputHandler.h"

namespace png {

	struct GLHelper {
		static bool init();
		static void windowConfigInit();
		static void cleanup();
		


		static GLint width, height;
		static int windowPosX, windowPosY;
		static std::string title;
		static GLFWwindow* ptr_window;
		static GLFWmonitor* ptr_monitor;
		static const GLFWvidmode* monitorDimension;
		static bool isFullScreen;
		static GLFWwindow* windowStatus;


		

		static GLFWwindow* getWindowContext();
		static void getMonitorDimension(GLFWwindow* window);
		static void toggleFullscreen(GLFWwindow* window);
		static void toggleFullScreenKey(const InputEvents::Event& event);




	
	};
}