#include "GraphicsInclude.h"
#include <../glm/gtc/matrix_transform.hpp>
#include <../glm/gtc/type_ptr.hpp>  // Required for glm::value_ptr



class Camera {
public:
	glm::vec3 Position;
	glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -0.1f);
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	int width;
	int height;

	//float speed;

	Camera(int width, int heigth, glm::vec3 position);

	glm::mat4 Matrix();

	glm::mat4 getViewMatrix() const;

	glm::mat4 getProjectionMatrix() const;

	void moveForward(float speed);
	void moveBackward(float speed);
	void moveLeft(float speed);
	void moveRight(float speed);
	//void matrix(float FOV, float nearPlane, float farPlane, Shader& shader, const char* uniform);
};
