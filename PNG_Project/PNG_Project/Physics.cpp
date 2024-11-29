/*!************************************************************************
\file   Physics.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file declares the physics component.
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

//extern bool itemSelected;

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
		// GetCell function remains the same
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


	// Refactored function to check collision for all hotspots of an object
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

		//If there is a selected entity
		//if (currentEntity != NO_ENTITY) {
		//	currEntityPos = componentFactory.getComponentData<positionComponentType>(currentEntity).pos;
		//	currEntityScale = componentFactory.getComponentData<xformComponentType>(currentEntity).scale;

		//	int collisionFlag = CheckInstanceBinaryMapCollision(currEntityPos.x, currEntityPos.y,
		//		currEntityScale.x, currEntityScale.y);
		//	Vector2DType tempPosVec{};
		//	if (collisionFlag) {
		//		SnapToNearestCell(currEntityPos);
		//		componentFactory.setComponent<positionComponentType>(currentEntity, { currEntityPos });
		//	}
		//}

		// need create a grid object

		// find pos 


		// plant 4 images that looks like a grid

		/*
		TODO
		create more component for force, velocity and force
		apply force
		adding more component meaning adding parameters


		// for force


		*/

		


	}

	/**************************************************************************/
	/*!
		\brief
		Snaps the blue square to the center of the nearest grey square.

		\param blueSquarePos
		The current position of the blue square. This is updated to snap
		to the nearest grey square.
	*/
	/**************************************************************************/
	void SnapToNearestCell(Vector2DType& blueSquarePos) {
		// Define the four grey squares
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
	float CalculateDistance(float x1, float y1, float x2, float y2) {
		return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
	}

	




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
	//int CheckInstanceBinaryMapCollision(float PosX, float PosY,
	//	float scaleX, float scaleY) {
	//	int Flag = 0;

	//	// Calculate the hot spots for collision detection
	//	float left_x1 = PosX - scaleX / 2;
	//	float left_y1 = PosY + scaleY / 4;
	//	float left_x2 = PosX - scaleX / 2;
	//	float left_y2 = PosY - scaleY / 4;

	//	float right_x1 = PosX + scaleX / 2;
	//	float right_y1 = PosY + scaleY / 4;
	//	float right_x2 = PosX + scaleX / 2;
	//	float right_y2 = PosY - scaleY / 4;

	//	float top_x1 = PosX + scaleX / 4;
	//	float top_y1 = PosY + scaleY / 2;
	//	float top_x2 = PosX - scaleX / 4;
	//	float top_y2 = PosY + scaleY / 2;

	//	float bottom_x1 = PosX + scaleX / 4;
	//	float bottom_y1 = PosY - scaleY / 2;
	//	float bottom_x2 = PosX - scaleX / 4;
	//	float bottom_y2 = PosY - scaleY / 2;

	//	// Check collision for each hot spot
	//	if (GetCell(left_x1, left_y1) || GetCell(left_x2, left_y2)) {
	//		Flag |= COLLISION_LEFT;
	//	}
	//	if (GetCell(right_x1, right_y1) || GetCell(right_x2, right_y2)) {
	//		Flag |= COLLISION_RIGHT;
	//	}
	//	if (GetCell(top_x1, top_y1) || GetCell(top_x2, top_y2)) {
	//		Flag |= COLLISION_TOP;
	//	}
	//	if (GetCell(bottom_x1, bottom_y1) || GetCell(bottom_x2, bottom_y2)) {
	//		Flag |= COLLISION_BOTTOM;
	//	}
	//	return Flag;
	//}

	///**************************************************************************/
	///*!
	//	\brief
	//	Determines if a position falls within any of the grey squares.

	//	\param posX
	//	The x-coordinate of the point to check.

	//	\param posY
	//	The y-coordinate of the point to check.

	//	\return
	//	Returns true if the point is within a grey square, otherwise returns false.
	//*/
	///**************************************************************************/
	//bool GetCell(float posX, float posY)
	//{
	//	//Get each "grid's" coordinates and store here

	//	// Define the four grey squares
	//	float gridSize = 0.25f; // Size of each grey square
	//	Vector2DType greySquares[4] = {
	//		Vector2DType(0.15f, 0.15f),  // Top-right
	//		Vector2DType(-0.15f, 0.15f), // Top-left
	//		Vector2DType(-0.15f, -0.15f),// Bottom-left
	//		Vector2DType(0.15f, -0.15f)  // Bottom-right
	//	};

	//	// Check if the object's position falls within one of the grey squares
	//	for (int i = 0; i < 4; i++) {
	//		if (posX > greySquares[i].getX() - gridSize / 2 &&
	//			posX < greySquares[i].getX() + gridSize / 2 &&
	//			posY > greySquares[i].getY() - gridSize / 2 &&
	//			posY < greySquares[i].getY() + gridSize / 2) {
	//			return true;
	//		}
	//	}
	//	return false; // Not colliding with any grey square
	//}
} // end png
