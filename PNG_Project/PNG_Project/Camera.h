#pragma once
#include "GraphicsInclude.h"
#include <../glm/gtc/matrix_transform.hpp>
#include <../glm/gtc/type_ptr.hpp>  // Required for glm::value_ptr

#include "Vector3D.h"

namespace png {
	class Camera {
	public:
		Camera(float width, float height, glm::vec3 pos);

		//Matrix4x4 viewMatrix;
		//Vector3DType position;
		//Vector3DType orientation = Vector3DType(0.0f, 0.0f, -1.0f);
		//Vector3DType up = Vector3DType(0.0f, 1.0f, 0.0f);

		//glm::vec3 Position;
		//glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -0.1f);
		//glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);




		//Vector3DType Matrix();

		glm::mat4 getViewMatrix() const;

		void setOrthographicSize(float size);
		float &getOrthographicSize();

		void setNearPlane(float nearPlane);
		float getNearPlane() const;

		void setFarPlane(float farPlane);
		float getFarPlane() const;

		std::pair<float, float> getPosition() const;
		void setPosition(float x, float y);

		void screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight);

		glm::vec3& getPosition();

		glm::mat4 getProjectionMatrix() const;

		//void updatePositionFromOffset(Vector2DType& offset);


		//void matrix(float FOV, float nearPlane, float farPlane, Shader& shader, const char* uniform);

	private:
		float width;
		float height;

		glm::vec3 position;
		glm::vec3 orientation;
		glm::vec3 up;

		//Orthographic projection parameters
		float orthographicSize;
		float nearPlane;
		float farPlane;

	};
}
