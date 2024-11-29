#include "Camera.h"
#include "Shader.h"
#include "rendering.h"


namespace png {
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
		x = 2.f * x / screenWidth;
		y = 2.f * y / screenHeight;
		glm::mat4 inverseVP = glm::inverse(getProjectionMatrix() * glm::transpose(getViewMatrix()));
		glm::vec4 screenPos = glm::vec4(x, y, 0.0f, 1.0f);
		glm::vec4 worldPos = inverseVP * screenPos;
		x = worldPos.x;
		y = worldPos.y;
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