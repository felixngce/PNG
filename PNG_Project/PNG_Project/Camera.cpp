#include "Shader.h"
#include "rendering.h"
#include "Camera.h"


Camera::Camera(int width, int height, glm::vec3 position) {
	Camera::width = width;
	Camera::height = height;
	Position = position;
}

glm::mat4 Camera::Matrix() {
	/*glm::mat4 viewMatrix = glm::mat4(1.0f);
	glm::mat4 projectionMatrix = glm::mat4(1.0f);

	viewMatrix = glm::lookAt(Position, Position + Orientation, Up);
	projectionMatrix = glm::perspective(glm::radians(FOV), static_cast<float>(width) / static_cast<float>(height), nearPlane, farPlane);
	// hard coded fov, nearplane, farplane, NVM hardcoded in engine.cpp

	glUniformMatrix4fv(glGetUniformLocation(x, uniform), 1, GL_FALSE, glm::value_ptr(projectionMatrix * viewMatrix));*/
	glm::vec3 up(0.0f, 1.0f, 0.0f);
	std::cout << "Pos x" << Position.x << std::endl;
	glm::mat4 viewMatrix = glm::lookAt(Position, Position + glm::vec3(0.0f, 0.0f, -1.0f), up);
	//float left = -width / 2.0f;
	//float right = width / 2.0f;
	//float bottom = -height / 2.0f;
	//float top = height / 2.0f;
	//float near = -1.f;
	//float far = 1.0f;
	std::cout << "GL width + height" << width << " " << height << std::endl;
	std::cout << "Pos" << Position.x << " " << Position.y << std::endl;

	//viewMatrix = glm::translate(glm::mat4(1.0f), Position);

	return viewMatrix;
}

// view matrix
glm::mat4 Camera::getViewMatrix() const {
	return glm::lookAt(Position, Position + Orientation, Up);
}

// Get the projection matrix
glm::mat4 Camera::getProjectionMatrix() const {
	return glm::perspective(glm::radians(45.0f), static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);
}

// Move the camera forward
void Camera::moveForward(float speed) {
	Position += speed * Orientation;
}

// Move the camera backward
void Camera::moveBackward(float speed) {
	Position -= speed * Orientation;
}

// Move the camera to the left
void Camera::moveLeft(float speed) {
	Position -= glm::normalize(glm::cross(Orientation, Up)) * speed;
}

// Move the camera to the right
void Camera::moveRight(float speed) {
	Position += glm::normalize(glm::cross(Orientation, Up)) * speed;
}
