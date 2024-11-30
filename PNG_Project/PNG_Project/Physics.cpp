/*!************************************************************************
\file   Physics.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
		Felix Ng Chin Ee, 2301432, f.ng
\para	xiaoting.yu@digipen.edu
		f.ng@digipen.edu
\date   01/10/2024

\brief
This file defines the physics component.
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
#include "Physics.h"
#include "NewInputHandler.h"
#include <iostream>
#include "Window.h"
#include "Engine.h"
#include "rendering.h"

// Constants for collision detection
#define COLLISION_LEFT 0x01
#define COLLISION_RIGHT 0x02
#define COLLISION_TOP 0x04
#define COLLISION_BOTTOM 0x08


namespace png {
	physicsSystem::physicsSystem(factoryType& factoryRf) : componentFactory(factoryRf) {
	}

	bool physicsSystem::isTileInGrid(Vector2DType tilePos, Vector2DType gridPos, float gridWidth, float gridHeight) {		
		float halfGridWidth = gridWidth / 2;
		float halfGridHeight = gridHeight / 2;
		if (tilePos.getX() > gridPos.getX() - halfGridWidth &&
			tilePos.getX() < gridPos.getX() + halfGridWidth &&
			tilePos.getY() > gridPos.getY() - halfGridHeight &&
			tilePos.getY() < gridPos.getY() + halfGridHeight) {
			return true;
		}
		else {
			return false;
		}
	}

	// Determines if a given position falls within the boundaries of any of
	// the predefined grey squares.
	bool GetCell(float posX, float posY)
	{
		// Define the grey squares
		float gridSize = 0.25f; // Size of each grey square
		Vector2DType greySquares[4] = {
			Vector2DType(0.15f, 0.15f),  // Top-right
			Vector2DType(-0.15f, 0.15f), // Top-left
			Vector2DType(-0.15f, -0.15f),// Bottom-left
			Vector2DType(0.15f, -0.15f)  // Bottom-right
		};

		// Check if the object's position falls within one of the grey squares
		for (int i = 0; i < 4; i++) {
			if (posX > greySquares[i].getX() - gridSize / 2 &&
				posX < greySquares[i].getX() + gridSize / 2 &&
				posY > greySquares[i].getY() - gridSize / 2 &&
				posY < greySquares[i].getY() + gridSize / 2) {
				return true;
			}
		}
		return false;
	}


	// check collision for all hotspots of an object
	bool CheckHotSpotCollisions(
		float PosX1, float PosY1, float scaleX1, float scaleY1, // Object 1 (first object)
		float PosX2, float PosY2, float scaleX2, float scaleY2  // Object 2 (second object)
	) {
		// Calculate the hot spots for Object 1
		Vector2DType hotSpots1[4] = {
			Vector2DType(PosX1 - scaleX1 / 2, PosY1 + scaleY1 / 4),
			Vector2DType(PosX1 - scaleX1 / 2, PosY1 - scaleY1 / 4),
			Vector2DType(PosX1 + scaleX1 / 2, PosY1 + scaleY1 / 4),
			Vector2DType(PosX1 + scaleX1 / 2, PosY1 - scaleY1 / 4)
		};

		// Calculate the hot spots for Object 2
		Vector2DType hotSpots2[4] = {
			Vector2DType(PosX2 - scaleX2 / 2, PosY2 + scaleY2 / 4),
			Vector2DType(PosX2 - scaleX2 / 2, PosY2 - scaleY2 / 4),
			Vector2DType(PosX2 + scaleX2 / 2, PosY2 + scaleY2 / 4),
			Vector2DType(PosX2 + scaleX2 / 2, PosY2 - scaleY2 / 4)
		};

		// Check each hot spot of Object 1 against each hot spot of Object 2
		for (int i = 0; i < 4; i++) {
			if (GetCell(hotSpots1[i].getX(), hotSpots1[i].getY())) {
				return true;
			}
			for (int j = 0; j < 4; j++) {
				if (GetCell(hotSpots2[j].getX(), hotSpots2[j].getY())) {
					return true;
				}
			}
		}
		return false;
	}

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
	) {
		int Flag = 0;

		// Check collision for each object at their respective positions and scales
		if (CheckHotSpotCollisions(PosX1, PosY1, scaleX1, scaleY1, PosX2, PosY2, scaleX2, scaleY2)) {
			Flag |= COLLISION_LEFT;
		}
		if (CheckHotSpotCollisions(PosX1, PosY1, scaleX1, scaleY1, PosX2, PosY2, scaleX2, scaleY2)) {
			Flag |= COLLISION_RIGHT;
		}
		if (CheckHotSpotCollisions(PosX1, PosY1, scaleX1, scaleY1, PosX2, PosY2, scaleX2, scaleY2)) {
			Flag |= COLLISION_TOP;
		}
		if (CheckHotSpotCollisions(PosX1, PosY1, scaleX1, scaleY1, PosX2, PosY2, scaleX2, scaleY2)) {
			Flag |= COLLISION_BOTTOM;
		}

		return Flag;
	}

	struct collisionDataNeeded {
		boxCollider2DComponentType boxCollider;
		positionComponentType position;
	};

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
	void physicsSystem::update() {
		std::vector<collisionDataNeeded> gridData;
		size_t maxEntity = componentFactory.getMaxEntity();
	

		for (int i = 0; i < maxEntity; ++i) {
			if (!componentFactory.entityIsActive(i)) continue;
			// Get the collider and position data for the entity at index i
			positionComponentType position = componentFactory.getComponentData<positionComponentType>(i);
			boxCollider2DComponentType tempColliderData = componentFactory.getComponentData<boxCollider2DComponentType>(i);

			// If the object is not grid-based (non-grid)
			if (!tempColliderData.isGrid) {
				// Loop through all entities again to check collision with grid objects
				for (int j = 0; j < maxEntity; ++j) {
					// Get the collider and position data for the object j
					boxCollider2DComponentType otherColliderData = componentFactory.getComponentData<boxCollider2DComponentType>(j);
					positionComponentType otherPosition = componentFactory.getComponentData<positionComponentType>(j);

					// If object j is a grid object, check collision with the non-grid object i
					if (otherColliderData.isGrid) {
						// Perform collision check between non-grid object i and grid object j
						if (CheckInstanceBinaryMapCollision(position.pos.x, position.pos.y, tempColliderData.width / 2, tempColliderData.height / 2,
						otherPosition.pos.x, otherPosition.pos.y, otherColliderData.width/ 2, otherColliderData.height/2)) {
							// Handle the collision
							componentFactory.setComponent<positionComponentType>(i, otherPosition);
						}
					}
				}
			}
			
			// If the object is grid-based, check collision with other grid objects
			else {
				// i is non-grid, j is grid
				// Loop through all other grid-based objects
				for (int j = i + 1; j < maxEntity; ++j) {
					// Get the collider and position data for the object j
					boxCollider2DComponentType otherColliderData = componentFactory.getComponentData<boxCollider2DComponentType>(j);
					positionComponentType otherPosition = componentFactory.getComponentData<positionComponentType>(j);

					// If both objects are grid objects, check collision between them
					if (otherColliderData.isGrid) {
						// Perform collision check between grid object i and grid object j
						if (CheckInstanceBinaryMapCollision(position.pos.x, position.pos.y, tempColliderData.width / 2, tempColliderData.height / 2,
							otherPosition.pos.x, otherPosition.pos.y, otherColliderData.width / 2, otherColliderData.height / 2)) {
							// Handle the collision
							componentFactory.setComponent<positionComponentType>(j, position);
						}
					}
				}
			}
		}

		// draw 4 grey squares below for snapping testing
		// collision with mouse to move shape around
		constexpr size_t NO_ENTITY = std::numeric_limits<size_t>::max(); // or any other value that represents "none"
		//Selected entity from GUI menu
		//entityType currentEntity = engineType::getSelectedEntity();
		//Selected pos and scale
		Vector2DType currEntityPos{};
		Vector2DType currEntityScale{};

	}

	/**************************************************************************/
	/*!
		\brief
		Snaps a square object to the center of the nearest grid square cell.

		\param blueSquarePos
		The position of the square. This is updated to snap to the nearest grid square.
	*/
	/**************************************************************************/
	void SnapToNearestCell(Vector2DType& blueSquarePos) {
		// Define the four squares
		Vector2DType greySquares[4] = {
			Vector2DType(0.15f, 0.15f),  // Top-right
			Vector2DType(-0.15f, 0.15f), // Top-left
			Vector2DType(-0.15f, -0.15f),// Bottom-left
			Vector2DType(0.15f, -0.15f)  // Bottom-right
		};

		// Track the nearest grey square
		Vector2DType nearestSquare = greySquares[0];
		float minDistance = CalculateDistance(blueSquarePos.getX(),
			blueSquarePos.getY(),
			greySquares[0].getX(),
			greySquares[0].getY());

		// Iterate through all grey squares to find the nearest one
		for (int i = 1; i < 4; ++i) {
			float distance = CalculateDistance(blueSquarePos.getX(),
				blueSquarePos.getY(),
				greySquares[i].getX(),
				greySquares[i].getY());
			if (distance < minDistance) {
				minDistance = distance;
				nearestSquare = greySquares[i];
			}
		}

		// Snap to the nearest square
		blueSquarePos.setX(nearestSquare.getX());
		blueSquarePos.setY(nearestSquare.getY());
	}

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
	float CalculateDistance(float x1, float y1, float x2, float y2) {
		return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
	}

} // end png
