#pragma once
/*!************************************************************************
\file   Physics.h
\author Yu XiaoTing, xiaoting.yu, 2301512
		Felix Ng Chin Ee, 2301432, f.ng
\para	xiaoting.yu@digipen.edu
		f.ng@digipen.edu
\date   01/10/2024

\brief
This file declares the physics component.
it contains the definition of snapping object to the background.
it implements a basic physics system with snapping and collision
detection where the object can be marked as grid and also a
moving object that can be dragged around and snapped
to the grid cell when the dragging ends.

The functions consists of
- isTileInGrid
- CheckInstanceBinaryMapCollision
- CheckHotSpotCollisions
- GetCell
- CalculateDistance
- SnapToNearestCell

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

	class physicsSystem {
	public:
		/**************************************************************************/
		/*!
			\brief
			Constructor for the `physicsSystem` class, initializing it with a reference
			to a factory.

			\param factoryRf
			A reference to the factory used to create and manage components.
		*/
		/**************************************************************************/
		physicsSystem(factoryType& factoryRf);

		/**************************************************************************/
		/*!
			\brief
			Checks whether a tile is within a grid based on its position and the grid's
			position and dimensions.

			\param tilePos
			The position of the tile.

			\param gridPos
			The position of the grid.

			\param gridWidth
			The width of the grid.

			\param gridHeight
			The height of the grid.

			\return
			Returns `true` if the tile is within the grid; otherwise, returns `false`.
		*/
		/**************************************************************************/
		static bool isTileInGrid(Vector2DType tilePos, Vector2DType gridPos, float gridWidth, float gridHeight);

		/**************************************************************************/
		/*!
			\brief
			Updates the physics system by checking collisions and resolving them,
			as well as handling the snapping of entities to grids.

			\details
			This function processes all active entities, checks for collisions
			between grid and non-grid objects, and updates their positions accordingly.
			It also handles grid-based snapping.
		*/
		/**************************************************************************/
		void update();
	private:
		factoryType& componentFactory;

	};

	/**************************************************************************/
	/*!
		\brief
		Performs collision checks for two objects and returns a flag indicating
		the side(s) of collision.

		\param PosX1
		The x-coordinate of the first object.

		\param PosY1
		The y-coordinate of the first object.

		\param scaleX1
		The width of the first object.

		\param scaleY1
		The height of the first object.

		\param PosX2
		The x-coordinate of the second object.

		\param PosY2
		The y-coordinate of the second object.

		\param scaleX2
		The width of the second object.

		\param scaleY2
		The height of the second object.

		\return
		Returns an integer flag indicating the sides of collision
		(e.g., left, right, top, bottom).
	*/
	/**************************************************************************/
	int CheckInstanceBinaryMapCollision(
		float PosX1, float PosY1, float scaleX1, float scaleY1, // Object 1 (first object)
		float PosX2, float PosY2, float scaleX2, float scaleY2  // Object 2 (second object)
	);

	/**************************************************************************/
	/*!
		\brief
		Checks for collisions between two objects based on their hot spots.

		\param PosX1
		The x-coordinate of the first object.

		\param PosY1
		The y-coordinate of the first object.

		\param scaleX1
		The width of the first object.

		\param scaleY1
		The height of the first object.

		\param PosX2
		The x-coordinate of the second object.

		\param PosY2
		The y-coordinate of the second object.

		\param scaleX2
		The width of the second object.

		\param scaleY2
		The height of the second object.

		\return
		Returns `true` if a collision is detected between the objects;
		otherwise, returns `false`.
	*/
	/**************************************************************************/
	bool CheckHotSpotCollisions(
		float PosX1, float PosY1, float scaleX1, float scaleY1, // Object 1 (first object)
		float PosX2, float PosY2, float scaleX2, float scaleY2  // Object 2 (second object)
	);

	/**************************************************************************/
	/*!
		\brief
		Determines if a given position falls within the boundaries of any of
		the predefined grey squares.

		\param posX
		The x-coordinate of the position.

		\param posY
		The y-coordinate of the position.

		\return
		Returns `true` if the position is inside one of the grey squares;
		otherwise, returns `false`.
	*/
	/**************************************************************************/
    bool GetCell(float posX, float posY);

	/**************************************************************************/
	/*!
		\brief
		Calculates the distance between two points in a 2D space.

		\param x1
		The x-coordinate of the first point.

		\param y1
		The y-coordinate of the first point.

		\param x2
		The x-coordinate of the second point.

		\param y2
		The y-coordinate of the second point.

		\return
		Returns the calculated distance as a float.
	*/
	/**************************************************************************/
	float CalculateDistance(float x1, float y1, float x2, float y2);

	/**************************************************************************/
	/*!
		\brief
		Snaps a square object to the center of the nearest grid square cell.

		\param blueSquarePos
		The position of the square. This is updated to snap to the nearest grid square.
	*/
	/**************************************************************************/
	void SnapToNearestCell(Vector2DType& blueSquarePos);
}

