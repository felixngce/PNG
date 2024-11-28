/*!************************************************************************
\file   Window.cpp
\author Peh Jun Wei Gabriel, peh.j, 2301454
\par    peh.j@digipen.edu
\date   04/10/2024

\brief
This file implements the GLHelper class, which is responsible for managing
the initialization, configuration, and cleanup of an OpenGL window using GLFW.

The functions consist of:
- init()
  Initializes the GLFW window and sets up the OpenGL context.

- windowConfigInit()
  Reads the window configuration (width, height, title) from a file.

- cleanup()
  Cleans up and terminates the GLFW window.

- getWindowContext()
  Returns the current GLFW window context.

**************************************************************************/

#include "Window.h"
#include <iostream>
#include <sstream>
#include "File.h"


namespace png {
	// static data members declared in GLHelper
	GLint GLHelper::width;
	GLint GLHelper::height;
	std::string GLHelper::title;
	GLFWwindow* GLHelper::ptr_window;

	bool GLHelper::init() {
		GLHelper::windowConfigInit();

	// Part 1
	if (!glfwInit()) {
		// Unable to print onto guiwindow because window isnt initialised. 
		// Throwing to Log file instead.
		throw("GLFW init has failed - abort program!");
	}

	// Before asking GLFW to create an OpenGL context, we specify the minimum constraints in that context:
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);
	glfwWindowHint(GLFW_RED_BITS, 8); glfwWindowHint(GLFW_GREEN_BITS, 8);
	glfwWindowHint(GLFW_BLUE_BITS, 8); glfwWindowHint(GLFW_ALPHA_BITS, 8);

	GLHelper::ptr_window = glfwCreateWindow(GLHelper::width, GLHelper::height, GLHelper::title.c_str(), NULL, NULL);
	if (!GLHelper::ptr_window) {

		glfwTerminate(); 
		// Unable to print onto window because window isnt initialised. 
		// Throwing to Log file instead.
		throw("GLFW unable to create OpenGL context - abort program"); 
	}

		glfwMakeContextCurrent(GLHelper::ptr_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {

		// Unable to print onto window because window isnt initialised. 
		// Throwing to Log file instead.
		throw("Failed to initialize GLAD");
		
	}
	
	glViewport(0, 0, GLHelper::width, GLHelper::height);

	return true;
}

	void GLHelper::windowConfigInit() {
		std::string content = fileManagerType::getInstance().readFile("config.txt");
		std::stringstream ss(content);
		std::string line{};
		if (std::getline(ss, line)) {
			GLHelper::width = std::stoi(line);
		}

		if (std::getline(ss, line)) {
			GLHelper::height = std::stoi(line);
		}

		if (std::getline(ss, line)) {
			GLHelper::title = line;
		}

	}

	// testing window minimize function

	//void WindowFocusCallback(GLFWwindow* window, int focused) {
	//	std::cout << "is window minimize function even called" << std::endl;
	//	if (!focused) {
	//		// minimize window
	//		glfwIconifyWindow(window);
	//	}
	//}

	/*void MinimizeWindow(GLFWwindow* window) {
		glfwIconifyWindow(window);
		std::cout << "Window minimized!" << std::endl;
	}*/

	void GLHelper::cleanup() {
		// Part 1
		glfwTerminate();
	}

	GLFWwindow* GLHelper::getWindowContext()
	{
		return ptr_window;
	}

	//void update() {
	//	glfwMakeContextCurrent(ptr_window);

	//	// Main loop
	//	while (!glfwWindowShouldClose(ptr_window)) {
	//		glfwPollEvents();
	//		HandleInput(window); // Call HandleInput to check key press and minimize window
	//	}
	//}

}

