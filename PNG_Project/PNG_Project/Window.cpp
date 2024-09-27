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
		std::cout << "GLFW init has failed - abort program!!!" << std::endl;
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
	std::cout << GLHelper::ptr_window;
	if (!GLHelper::ptr_window) {
		std::cerr << "GLFW unable to create OpenGL context - abort program\n";
		glfwTerminate();
		return false;
	}

	glfwMakeContextCurrent(GLHelper::ptr_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD" << std::endl;
	}
	
	glViewport(0, 0, GLHelper::width, GLHelper::height);


}


void GLHelper::cleanup() {
	// Part 1
	glfwTerminate();
}

GLFWwindow* GLHelper::getWindowContext()
{
	return ptr_window;
}


