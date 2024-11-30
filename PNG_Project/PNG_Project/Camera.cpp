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

// file headers
#include "Camera.h"
#include "Shader.h"
#include "rendering.h"


namespace png {
	Camera::Camera(float camWidth, float camHeight, glm::vec3 pos) : width(camWidth), height(camHeight), position(pos),
		orientation(0.0f, 0.0f, -1.f), up(0.f, 1.f, 0.f), orthographicSize(height / 2.0f), nearPlane(-10.f), farPlane(10.f) {
		
	}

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

	void Camera::setNearPlane(float nearPlane) {
		this->nearPlane = nearPlane;
	}

	float Camera::getNearPlane() const {
		return nearPlane;
	}

	void Camera::setFarPlane(float farPlane) {
		this->farPlane = farPlane;
	}

	float Camera::getFarPlane() const {
		return farPlane;
	}

	void Camera::screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight) {
		float aspectRatio = width / height;
		float orthoHalfWidth = orthographicSize * aspectRatio;

		// Normalize screen coordinates
		x = 2.f * x / screenWidth;
		y = 2.f * y / screenHeight;

		// Compute inverse of the View-Projection matrix
		glm::mat4 inverseVP = glm::inverse(getProjectionMatrix() * glm::transpose(getViewMatrix()));
		
		// Transform screen coordinates to world coordinates
		glm::vec4 screenPos = glm::vec4(x, y, 0.0f, 1.0f);
		glm::vec4 worldPos = inverseVP * screenPos;

		// Extract world coordinates
		x = worldPos.x;
		y = worldPos.y;
	}

	glm::vec3& Camera::getPosition() {
		return position;
	}

}