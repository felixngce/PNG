#pragma once
/*!************************************************************************
\file   Physics.h
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file defines the physics component.
it contains the definition of snapping object to the background.
it implements a basic physics system with snapping and collision
detection where a blue square can be dragged around and snapped
to the nearest grid cell when the dragging ends.
There are four grey squares drawn on the screen, and collision
detection checks whether the blue square collides with these
grey squares during dragging

The functions consist of:
- update
Updates the physics system by drawing squares, handling mouse-object
collision, and snapping the blue square to the nearest grey square.

- CheckInstanceBinaryMapCollision
Checks for collisions between the blue square and grey squares based
on the object's position and scale.

- GetCell
Determines if a position falls within any of the grey squares.

- CalculateDistance
Calculates the Euclidean distance between two points in 2D space.

- SnapToNearestCell
Snaps the blue square to the center of the nearest grey square.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/

// Headers
#include "System.h"
#include "Vector2D.h"

// Temp
#include <vector>
#include <string>
#include <iostream>
#include <math.h>
#include <limits>


namespace png {

	/**************************************************************************/
	/*!
		\brief
		Updates the physics system by drawing squares, handling mouse-object
		collision, and snapping the blue square to the nearest grey square.

		This function draws 4 grey squares, tracks the mouse position, detects
		collision with a moveable blue square, and moves it. If the blue square
		collides with a grey square, it snaps to the nearest square.
	*/
	/**************************************************************************/
	class physicsSystem {
	public:
		physicsSystem(factoryType& factoryRf);
		static bool isTileInGrid(Vector2DType tilePos, Vector2DType gridPos, float tileWidth, float tileHeight);


		void update();
	private:
		factoryType& componentFactory;

	};



	/**************************************************************************/
	/*!
		\brief
		Checks for collisions between the blue square and grey squares based
		on the object's position and scale.

		\param PosX
		The x-coordinate of the blue square.

		\param PosY
		The y-coordinate of the blue square.

		\param scaleX
		The width of the blue square.

		\param scaleY
		The height of the blue square.

		\return
		Returns a flag indicating whether a collision has occurred, and which
		side of the square collided (left, right, top, bottom).
	*/
	/**************************************************************************/
    int CheckInstanceBinaryMapCollision(float PosX, float PosY, float scaleX, float scaleY);

	/**************************************************************************/
	/*!
		\brief
		Determines if a position falls within any of the grey squares.

		\param posX
		The x-coordinate of the point to check.

		\param posY
		The y-coordinate of the point to check.

		\return
		Returns true if the point is within a grey square, otherwise returns false.
	*/
	/**************************************************************************/
    bool GetCell(float posX, float posY);

	/**************************************************************************/
	/*!
		\brief
		Calculates the Euclidean distance between two points in 2D space.

		\param x1
		The x-coordinate of the first point.

		\param y1
		The y-coordinate of the first point.

		\param x2
		The x-coordinate of the second point.

		\param y2
		The y-coordinate of the second point.

		\return
		Returns the distance between the two points.
	*/
	/**************************************************************************/
	float CalculateDistance(float x1, float y1, float x2, float y2);

	/**************************************************************************/
	/*!
		\brief
		Snaps the blue square to the center of the nearest grey square.

		\param blueSquarePos
		The current position of the blue square. This is updated to snap
		to the nearest grey square.
	*/
	/**************************************************************************/
	void SnapToNearestCell(Vector2DType& blueSquarePos);
}


