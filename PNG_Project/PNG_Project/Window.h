#pragma once
/*!************************************************************************
\file   Window.h
\author Peh Jun Wei Gabriel, peh.j, 2301454
		Sherrayne Chloe Tay, tay,h, 2301535
\par    peh.j@digipen.edu
		tay.h@digipen.edu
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
		/**************************************************************************/
		/*!
			\brief
			Initializes the OpenGL context and creates a GLFW window.

			\details
			- This function configures the OpenGL context by setting various GLFW hints (such as context version and buffer settings).
			- It then initializes GLFW, creates a window, and loads OpenGL functions using GLAD.
			- If any initialization step fails, it throws an error and terminates the program.
			- The function also sets the OpenGL viewport to match the window dimensions.

			\return
			Returns `true` if initialization is successful, otherwise throws an error.
		 */
		 /**************************************************************************/
		static bool init();

		/**************************************************************************/
		/*!
			\brief
			Initializes the window configuration by reading from a configuration file.

			\details
			- This function reads the configuration file (`config.txt`) to set the window width, height, and title.
			- It reads the values line by line and stores them in the static members `width`, `height`, and `title`.
		 */
		 /**************************************************************************/
		static void windowConfigInit();

		/**************************************************************************/
		/*!
			\brief
			Cleans up and terminates GLFW resources.

			\details
			- This function terminates GLFW and performs any necessary cleanup after the window is closed or the program ends.
		 */
		 /**************************************************************************/
		static void cleanup();
		


		static GLint width, height;
		static GLint texwidth, texheight;
		static GLfloat NDCWidth, NDCHeight;
		static GLint original_width, original_height;
		static int windowPosX, windowPosY;
		static std::string title;
		static GLFWwindow* ptr_window;
		static GLFWmonitor* ptr_monitor;
		static const GLFWvidmode* monitorDimension;
		static bool isFullScreen;
		static GLFWwindow* windowStatus;


		

		/**************************************************************************/
		/*!
			\brief
			Retrieves the GLFW window context.

			\return
			Returns a pointer to the GLFW window context (`GLFWwindow*`).
		 */
		 /**************************************************************************/
		static GLFWwindow* getWindowContext();
		static void getMonitorDimension(GLFWwindow* window);
		static void toggleFullscreen(GLFWwindow* window);
		static void toggleFullScreenKey(const InputEvents::Event& event);




	
	};

}
