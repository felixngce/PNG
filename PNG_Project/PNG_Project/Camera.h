#pragma once

/*!************************************************************************
\file   Camera.h
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   30/11/2024

\brief
This file declares the functions needed for camera.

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

// includes header
#include "GraphicsInclude.h"
#include <../glm/gtc/matrix_transform.hpp>
#include <../glm/gtc/type_ptr.hpp>  // Required for glm::value_ptr

#include "Vector3D.h"

namespace png {
	class Camera {
	public:
		/**************************************************************************/
		/*!
			\brief
			Constructs a `Camera` object with specified dimensions and position.

			\param camWidth
			The width of the camera's viewport.

			\param camHeight
			The height of the camera's viewport.

			\param pos
			The initial position of the camera in world space.
		 */
		 /**************************************************************************/
		Camera(float width, float height, glm::vec3 pos);

		/**************************************************************************/
		/*!
			\brief
			Computes the view matrix for the camera, which transforms world
			coordinates into camera coordinates.

			\return
			A 4x4 view matrix.
		 */
		 /**************************************************************************/
		glm::mat4 getViewMatrix() const;

		/**************************************************************************/
		/*!
			\brief
			Sets the orthographic size of the camera's projection.

			\param size
			The new orthographic size.
		 */
		 /**************************************************************************/
		void setOrthographicSize(float size);

		/**************************************************************************/
		/*!
			\brief
			Gets the current orthographic size of the camera's projection.

			\return
			A reference to the orthographic size value.
		 */
		 /**************************************************************************/
		float &getOrthographicSize();

		/**************************************************************************/
		/*!
			\brief
			Sets the near clipping plane distance for the camera's projection.

			\param nearPlane
			The distance to the near clipping plane.
		 */
		 /**************************************************************************/
		void setNearPlane(float nearPlane);

		/**************************************************************************/
		/*!
			\brief
			Gets the near clipping plane distance for the camera's projection.

			\return
			The distance to the near clipping plane.
		 */
		 /**************************************************************************/
		float getNearPlane() const;

		/**************************************************************************/
		/*!
			\brief
			Sets the far clipping plane distance for the camera's projection.

			\param farPlane
			The distance to the far clipping plane.
		 */
		 /**************************************************************************/
		void setFarPlane(float farPlane);

		/**************************************************************************/
		/*!
			\brief
			Gets the far clipping plane distance for the camera's projection.

			\return
			The distance to the far clipping plane.
		 */
		 /**************************************************************************/
		float getFarPlane() const;

		std::pair<float, float> getPosition() const;
		void setPosition(float x, float y);
		/**************************************************************************/
		/*!
			\brief
			Converts screen coordinates to world coordinates using the camera's
			view and projection matrices.

			\param x
			Reference to the x-coordinate of the screen position. The value is updated
			to the corresponding world coordinate.

			\param y
			Reference to the y-coordinate of the screen position. The value is updated
			to the corresponding world coordinate.

			\param screenWidth
			The width of the screen in pixels.

			\param screenHeight
			The height of the screen in pixels.
		 */
		 /**************************************************************************/
		void screenToWorldCoords(float& x, float& y, float screenWidth, float screenHeight);




		/**************************************************************************/
		/*!
			\brief
			Gets the current position of the camera in world space.

			\return
			A reference to the camera's position vector.
		 */
		 /**************************************************************************/
		glm::vec3& getPosition();

		/**************************************************************************/
		/*!
			\brief
			Computes the projection matrix for the camera, which defines the
			viewing volume in an orthographic projection.

			\return
			A 4x4 orthographic projection matrix.
		 */
		 /**************************************************************************/
		glm::mat4 getProjectionMatrix() const;

		
	private:
		/**************************************************************************/
		/*!
			\brief
			The width of the camera's viewport in world units.
		 */
		 /**************************************************************************/
		float width;

		/**************************************************************************/
		/*!
			\brief
			The height of the camera's viewport in world units.
		 */
		 /**************************************************************************/
		float height;

		/**************************************************************************/
		/*!
			\brief
			The position of the camera in world space.
		 */
		 /**************************************************************************/
		glm::vec3 position;

		/**************************************************************************/
		/*!
			\brief
			The orientation of the camera, representing the direction the camera
			is looking at in world space.
		 */
		 /**************************************************************************/
		glm::vec3 orientation;

		/**************************************************************************/
		/*!
			\brief
			The up vector of the camera, representing the camera's upward direction
			in world space.
		 */
		 /**************************************************************************/
		glm::vec3 up;

		//Orthographic projection parameters
		/**************************************************************************/
		/*!
			\brief
			The orthographic size of the camera's projection, defining half the
			height of the orthographic view.
		 */
		 /**************************************************************************/
		float orthographicSize;

		/**************************************************************************/
		/*!
			\brief
			The distance to the near clipping plane of the camera's projection.
		 */
		 /**************************************************************************/
		float nearPlane;

		/**************************************************************************/
		/*!
			\brief
			The distance to the far clipping plane of the camera's projection.
		 */
		 /**************************************************************************/
		float farPlane;

	};
}
