#include "Window.h"
#include <iostream>

// static data members declared in GLHelper
GLint GLHelper::width;
GLint GLHelper::height;
std::string GLHelper::title;
GLFWwindow* GLHelper::ptr_window;

bool GLHelper::init(GLint width, GLint height, std::string title) {
	GLHelper::width = width;
	GLHelper::height = height;
	GLHelper::title = title;

	// Part 1
	if (!glfwInit()) {
		// Unable to print onto guiwindow because window isnt initialised. 
		// Throwing to Log file instead.
		throw("GLFW init has failed - abort program!");
		return false;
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

	GLHelper::ptr_window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
	if (!GLHelper::ptr_window) {

		glfwTerminate(); 
		// Unable to print onto window because window isnt initialised. 
		// Throwing to Log file instead.
		throw("GLFW unable to create OpenGL context - abort program"); 
		
		return false;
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


void GLHelper::cleanup() {
	// Part 1
	glfwTerminate();
}

GLFWwindow* GLHelper::getWindowContext()
{
	return ptr_window;
}


