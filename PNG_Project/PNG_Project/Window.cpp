/*!************************************************************************
\file   Window.cpp
\author Peh Jun Wei Gabriel, peh.j, 2301454
		Sherrayne Chloe Tay, tay,h, 2301535
\par    peh.j@digipen.edu
		tay.h@digipen.edu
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

	GLint GLHelper::texwidth;
	GLint GLHelper::texheight;
	GLint GLHelper::original_width;
	GLfloat GLHelper::NDCHeight;
	GLfloat GLHelper::NDCWidth;
	GLint GLHelper::original_height;
	int GLHelper::windowPosX{ 0 };
	int	GLHelper::windowPosY{ 0 };
	std::string GLHelper::title;
	GLFWwindow* GLHelper::ptr_window;
	const GLFWvidmode* GLHelper::monitorDimension = nullptr;
	GLFWmonitor* GLHelper::ptr_monitor;
	bool GLHelper::isFullScreen = true;
	 GLFWwindow* GLHelper::windowStatus = nullptr;
	 void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
		 (void)window;
		 float w = (float)height * 1600.0f / 900.0f;
		 float h = (float)width * 900.0f / 1600.0f;
		 if (height != 0 && width != 0) {
			 if (w / (float)height > width / h) {
				GLHelper::NDCHeight = static_cast<GLfloat>(height/height);
				GLHelper::NDCWidth = static_cast<GLfloat>(width/width);
			 }
			 else {
				GLHelper::NDCWidth = static_cast<GLfloat>(width/width);
				GLHelper::NDCHeight = static_cast<GLfloat>(height/height);
			 }
			
			 GLHelper::width = width;
			 GLHelper::height = height;
			 GLHelper::texwidth = static_cast<GLint>(w);
			 GLHelper::texheight = static_cast<GLint>(h);
		 }

		 glViewport(0, 0, GLHelper::width, GLHelper::height); // Update viewport size

	 }
	void errorCallback(int error, const char* description) {
		std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
	}

	bool GLHelper::init() {
		GLHelper::windowConfigInit();
		InputHandler::dispatcher.registerListener(
			typeid(InputEvents::KeyEvent),
			&png::GLHelper::toggleFullScreenKey
		);
		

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
	
#ifdef ENABLE_EDITOR
#else
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
#endif
	GLHelper::ptr_window = glfwCreateWindow(GLHelper::width, GLHelper::height, GLHelper::title.c_str(), NULL, NULL);
	if (!GLHelper::ptr_window) {

		glfwTerminate(); 
		// Unable to print onto window because window isnt initialised. 
		// Throwing to Log file instead.
		glfwSetErrorCallback(errorCallback);

		throw("GLFW unable to create OpenGL context - abort program"); 
	}

		glfwMakeContextCurrent(GLHelper::ptr_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {

		// Unable to print onto window because window isnt initialised. 
		// Throwing to Log file instead.
		throw("Failed to initialize GLAD");
		
	}
	
	glViewport(0, 0, GLHelper::width, GLHelper::height);
#ifdef ENABLE_EDITOR
#else
	glfwSetFramebufferSizeCallback(ptr_window, framebuffer_size_callback);
	toggleFullscreen(GLHelper::ptr_window);
	glfwSetInputMode(GLHelper::ptr_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
#endif
	return true;
}

	void GLHelper::windowConfigInit() {
#ifdef ENABLE_EDITOR
		std::string content = fileManagerType::getInstance().readFile("../Extern/Assets/Window/config.txt");
#else
		std::string content = fileManagerType::getInstance().readFile("../Extern/Assets/Window/Runtime_config.txt");
#endif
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
		GLHelper::NDCWidth = 1.0f;
		GLHelper::NDCHeight = 1.0f;
	}

	void GLHelper::cleanup() {
		// Part 1
		glfwTerminate();
	}

	GLFWwindow* GLHelper::getWindowContext()
	{
		return ptr_window;
	}
	
	void GLHelper::getMonitorDimension(GLFWwindow* window) {
		// Get the primary monitor
		ptr_monitor = glfwGetPrimaryMonitor();
		if (!ptr_monitor) {
			std::cerr << "Failed to get primary monitor\n";
			glfwDestroyWindow(window);
			glfwTerminate();
			return;
		}

		// Retrieve the monitor's video mode
		GLHelper::monitorDimension = glfwGetVideoMode(ptr_monitor);

		// Store monitor's width and height
		int monitorWidth = GLHelper::monitorDimension->width;
		int monitorHeight = GLHelper::monitorDimension->height;

		// Print monitor resolution
		std::cout << "Monitor Resolution: " << monitorWidth << "x" << monitorHeight << '\n';
	 }

	void GLHelper::toggleFullscreen(GLFWwindow* window) {
		if (glfwGetWindowMonitor(window)) {
	
			// Switch to windowed mode
			glfwSetWindowMonitor(window, nullptr, windowPosX, windowPosY, GLHelper::original_width, GLHelper::original_height, 0);
			std::cout << "Switched to windowed mode.\n";

		}
		else if (!glfwGetWindowMonitor(window)) {

			// Save current window position and size
			glfwGetWindowPos(window, &windowPosX, &windowPosY);
			glfwGetWindowSize(window, &GLHelper::original_width, &GLHelper::original_height);

			GLHelper::getMonitorDimension(window);
			
			glfwSetWindowMonitor(window, ptr_monitor, 0, 0, monitorDimension->width, monitorDimension->height, monitorDimension->refreshRate);
			//GLHelper::width = monitorDimension->width; 
			//GLHelper::height = monitorDimension->height;
			std::cout << "Switched to fullscreen mode.\n";

	
		}
	}

	void GLHelper::toggleFullScreenKey(const InputEvents::Event& event) {

		const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);


		if (keyEvent.key == GLFW_KEY_F11 && keyEvent.action == InputEvents::Action::PRESS) {
			toggleFullscreen(windowStatus); // Toggle between fullscreen and windowed mode
		}


	}
	

}
