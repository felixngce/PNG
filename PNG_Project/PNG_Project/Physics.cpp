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
#include "Drawing.h"
#include "InputHandler.h"
#include <iostream>

// Constants for collision detection
#define COLLISION_LEFT 0x01
#define COLLISION_RIGHT 0x02
#define COLLISION_TOP 0x04
#define COLLISION_BOTTOM 0x08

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
	void physicsSystem::update() {
		// draw 4 grey squares below for snapping testing
		Renderer::DrawSquare(Vector2DType{ 0.26, 0.26f }, 0.0f, Vector2DType{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vector2DType{ -0.26, 0.26f }, 0.0f, Vector2DType{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vector2DType{ -0.26, -0.26f }, 0.0f, Vector2DType{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vector2DType{ 0.26, -0.26f }, 0.0f, Vector2DType{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);

		// current mouse position
		double mouseX, mouseY;
		InputHandler::getMousePosition(mouseX, mouseY);

		// Screen dimensions
		const float screenWidth = 1640.0f;
		const float screenHeight = 980.0f;


		// Convert mouse position to normalized coordinates
		float normalizedX = (static_cast<float>(mouseX) / (screenWidth / 2.0f)) - 1.0f;
		float normalizedY = ((screenHeight - static_cast<float>(mouseY)) / (screenHeight / 2.0f) - 1.0f);
		normalizedX *= 4.0f;
		normalizedY *= 2.25f;

		// Position and scale of a moveable blue square
		static Vector2DType blueSquarePos = Vector2DType{ 1.5f, -0.5f };
		Vector2DType blueSquareScale = Vector2DType{ 0.5f, 0.5f };

		// flag for moving the square around
		static bool isDragging = false;

		// collision with mouse to move shape around
		if ((normalizedX > (blueSquarePos.getX() - (blueSquareScale.getX() / 2))) &&
			(normalizedX < (blueSquarePos.getX() + (blueSquareScale.getX() / 2))) &&
			(normalizedY > (blueSquarePos.getY() - (blueSquareScale.getY() / 2))) &&
			(normalizedY < (blueSquarePos.getY() + (blueSquareScale.getY() / 2)))) {

			// Check if the left mouse button is pressed
			if (InputHandler::isMouseLeftButtonPressed()) {
				isDragging = true;
			}
		}
		
		if (isDragging) {
			if (!InputHandler::isMouseLeftButtonPressed()) {
				isDragging = false;
			}
			// update position
			blueSquarePos.setX(normalizedX);
			blueSquarePos.setY(normalizedY);

			// collision detection
			int collisionFlag = CheckInstanceBinaryMapCollision(blueSquarePos.getX(), blueSquarePos.getY(),
																blueSquareScale.getX(), blueSquareScale.getY());
			if (collisionFlag) {
				SnapToNearestCell(blueSquarePos);
			}
		}
		Renderer::DrawSquare(blueSquarePos, 0.0f, blueSquareScale, 0.f, 0.f, 1.f);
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
	void SnapToNearestCell(Vector2DType &blueSquarePos) {
		// Define the four grey squares
		Vector2DType greySquares[4] = {
			Vector2DType(0.26f, 0.26f),  // Top-right
			Vector2DType(-0.26f, 0.26f), // Top-left
			Vector2DType(-0.26f, -0.26f),// Bottom-left
			Vector2DType(0.26f, -0.26f)  // Bottom-right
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
	int CheckInstanceBinaryMapCollision(float PosX, float PosY, 
										float scaleX, float scaleY) {
		int Flag = 0;

		// Calculate the hot spots for collision detection
		float left_x1 = PosX - scaleX / 2;
		float left_y1 = PosY + scaleY / 4;
		float left_x2 = PosX - scaleX / 2;
		float left_y2 = PosY - scaleY / 4;

		float right_x1 = PosX + scaleX / 2;
		float right_y1 = PosY + scaleY / 4;
		float right_x2 = PosX + scaleX / 2;
		float right_y2 = PosY - scaleY / 4;

		float top_x1 = PosX + scaleX / 4;
		float top_y1 = PosY + scaleY / 2;
		float top_x2 = PosX - scaleX / 4;
		float top_y2 = PosY + scaleY / 2;

		float bottom_x1 = PosX + scaleX / 4;
		float bottom_y1 = PosY - scaleY / 2;
		float bottom_x2 = PosX - scaleX / 4;
		float bottom_y2 = PosY - scaleY / 2;

		// Check collision for each hot spot
		if (GetCell(left_x1, left_y1) || GetCell(left_x2, left_y2)) {
			Flag |= COLLISION_LEFT;
		}
		if (GetCell(right_x1, right_y1) || GetCell(right_x2, right_y2)) {
			Flag |= COLLISION_RIGHT;
		}
		if (GetCell(top_x1, top_y1) || GetCell(top_x2, top_y2)) {
			Flag |= COLLISION_TOP;
		}
		if (GetCell(bottom_x1, bottom_y1) || GetCell(bottom_x2, bottom_y2)) {
			Flag |= COLLISION_BOTTOM;
		}
		return Flag;
	}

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
	bool GetCell(float posX, float posY)
	{
		// Define the four grey squares
		float gridSize = 0.5f; // Size of each grey square
		Vector2DType greySquares[4] = {
			Vector2DType(0.26f, 0.26f),  // Top-right
			Vector2DType(-0.26f, 0.26f), // Top-left
			Vector2DType(-0.26f, -0.26f),// Bottom-left
			Vector2DType(0.26f, -0.26f)  // Bottom-right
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
		return false; // Not colliding with any grey square
	}
} // end png
