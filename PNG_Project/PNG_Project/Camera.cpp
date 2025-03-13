/*!************************************************************************
\file   Camera.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   30/11/2024

\brief
This file defines the functions needed for camera.

The functions includes:
- Constructor: Camera(float camWidth, float camHeight, glm::vec3 pos)
Initializes the camera with a specified viewport width, height, and
initial position. Sets default values for orientation, up direction,
orthographic size, and clipping planes.

- getViewMatrix()
Computes and returns the view matrix, which is used to transform world
coordinates into camera coordinates.

- getProjectionMatrix()
Computes and returns the orthographic projection matrix, defining the
camera's viewing volume.

- setOrthographicSize(float size)
Sets the size of the orthographic projection. A larger size means the
camera "sees" a larger area.

- getOrthographicSize()
Returns a reference to the orthographic size, allowing external
access and modification.

- setNearPlane(float nearPlane)
Sets the near clipping plane distance. Objects closer than this
distance are not rendered.

- getNearPlane()
Returns the distance of the near clipping plane.

- setFarPlane(float farPlane)
Sets the far clipping plane distance. Objects farther than this
distance are not rendered.

- getFarPlane()
Returns the distance of the far clipping plane.

- screenToWorldCoords(float& x, float& y, float screenWidth, float
screenHeight)
Converts screen coordinates (e.g., mouse position) into world coordinates
using the view and projection matrices.

- getPosition()
Returns a reference to the camera's position vector, allowing external
access and modification.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/
#include "Camera.h"
#include "rendering.h"


namespace png {

	void printGLMMatrix2(const glm::mat4& matrix) {
		std::cout << std::fixed << std::setprecision(4);  // Set precision for floating point
		for (int i = 0; i < 4; ++i) {
			std::cout << "| ";
			for (int j = 0; j < 4; ++j) {
				std::cout << matrix[i][j] << " ";
			}
			std::cout << "|" << std::endl;
		}
	}
	Camera::Camera(float camWidth, float camHeight, glm::vec3 pos) : width(camWidth), height(camHeight), position(pos),
		orientation(0.0f, 0.0f, -1.f), up(0.f, 1.f, 0.f), orthographicSize(height / 2.0f), nearPlane(-10.f), farPlane(10.f) {
		//GLint w = GLHelper::width, h = GLHelper::height;
		//float aspectRatio = static_cast<float>(w) / static_cast<float>(h);

		//projection = glm::ortho(-aspectRatio, aspectRatio, -1.0f, 1.0f, -1.0f, 1.0f); // Passed into shader
	}

	//Vector3DType Camera::Matrix() {
	//	/*glm::mat4 viewMatrix = glm::mat4(1.0f);
	//	 glm::mat4 projectionMatrix = glm::mat4(1.0f);
		
	//	 viewMatrix = glm::lookAt(Position, Position + Orientation, Up);
	//	 projectionMatrix = glm::perspective(glm::radians(FOV), static_cast<float>(width) / static_cast<float>(height), nearPlane, farPlane);
	//	 // hard coded fov, nearplane, farplane, NVM hardcoded in engine.cpp

	//	 glUniformMatrix4fv(glGetUniformLocation(x, uniform), 1, GL_FALSE, glm::value_ptr(projectionMatrix * viewMatrix));*/
	//	glm::vec3 up(0.0f, 1.0f, 0.0f);
	//	std::cout << "Pos x" << Position.x << std::endl;
	//	glm::mat4 viewMatrix = glm::lookAt(Position, Position + glm::vec3(0.0f, 0.0f, -1.0f), up);
	//	//float left = -width / 2.0f;
	//	//float right = width / 2.0f;
	//	//float bottom = -height / 2.0f;
	//	//float top = height / 2.0f;
	//	//float near = -1.f;
	//	//float far = 1.0f;
	//	std::cout << "GL width + height" << width << " " << height << std::endl;
	//	std::cout << "Pos" << Position.x << " " << Position.y << std::endl;

	//	//viewMatrix = glm::translate(glm::mat4(1.0f), Position);

	//	return viewMatrix;
	//}

	// view matrix
	glm::mat4 Camera::getViewMatrix() const {
		return glm::lookAt(position, position + orientation, up);
	}

	// Get the projection matrix
	glm::mat4 Camera::getProjectionMatrix() const {

		float aspectRatio = width / height;

		float orthoHalfWidth = orthographicSize * aspectRatio;

		float left = -orthoHalfWidth;
		float right = orthoHalfWidth;
		float bottom = -orthographicSize;
		float top = orthographicSize;

		return glm::ortho(left, right, bottom, top, nearPlane, farPlane);

	}

	std::pair<float, float> Camera::getPosition() const {
		return std::make_pair(width, height);
	}

	void Camera::setPosition(float x, float y) {
		position = glm::vec3(x, y, position.z);
	}

	void Camera::setOrthographicSize(float size) {
		orthographicSize = size;
	}

	float& Camera::getOrthographicSize(){
		return orthographicSize;
	}

	void Camera::setNearPlane(float nearPlaneVal) {
		this->nearPlane = nearPlaneVal;
	}

	float Camera::getNearPlane() const {
		return nearPlane;
	}

	void Camera::setFarPlane(float farPlaneVal) {
		this->farPlane = farPlaneVal;
	}

	float Camera::getFarPlane() const {
		return farPlane;
	}
	void Camera::screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight) {
		x = 2.f * x / screenWidth -1.f;
		y = 1.f - (2.f * y / screenHeight);
		//std::cout << "Proj Matrix" << std::endl;

		//printGLMMatrix2(getProjectionMatrix());
		//std::cout << "View Matrix" << std::endl;
		//printGLMMatrix2(getViewMatrix());
		#ifdef ENABLE_EDITOR
		glm::mat4 inverseVP = glm::inverse(getProjectionMatrix() * getViewMatrix());
		glm::vec4 screenPos = glm::vec4(x, y, 0.0f, 1.0f);
		glm::vec4 worldPos = inverseVP * screenPos;
		x = worldPos.x;
		y = worldPos.y;
		#else
		glm::vec3 tempPos = position;
		position = glm::vec3(position.x, -position.y, position.z);
		glm::mat4 inverseVP = glm::inverse(getProjectionMatrix() * getViewMatrix());
		glm::vec4 screenPos = glm::vec4(x, y, 0.0f, 1.0f);
		glm::vec4 worldPos = inverseVP * screenPos;
		x = worldPos.x;
		y = worldPos.y;
		position = tempPos;
		#endif
	}

	glm::vec3& Camera::getPosition() {
		return position;
	}



	//void Camera::updatePositionFromOffset(Vector2DType& offset) {
	//	// Get projection parameters from the orthographic matrix
	//	float aspectRatio = width / height;
	//	float orthoHalfWidth = orthographicSize * aspectRatio;

	//	// Convert the screen-space offset to world-space offset
	//	float worldOffsetX = offset.x * (2.0f * orthoHalfWidth / width); // Map X offset
	//	float worldOffsetY = offset.y * (2.0f * orthographicSize / height); // Map Y offset

	//	// Update the camera's position using the world-space offset
	//	position += glm::vec3(-worldOffsetX, worldOffsetY, 0.0f); // Negate X for intuitive dragging
	//}


}