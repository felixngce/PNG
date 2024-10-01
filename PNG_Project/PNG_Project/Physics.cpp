#include "Physics.h"
#include "Drawing.h"
//#include "Matrix3x3.h"
#include "InputHandler.h"

#include <iostream>;
//#include "Vector2D.h"

// TODO XT
/*
print if got collide or never
input mouse to object collision
Do the snapping. Clamping hotspot
*/

/*
this file defines the physics component.
it contains the definition of snapping object to the background

it implements a basic physics system with snapping and collision 
detection where a blue square can be dragged around and snapped 
to the nearest grid cell when the dragging ends. 
There are four grey squares drawn on the screen, and collision 
detection checks whether the blue square collides with these 
grey squares during dragging
*/

// Constants for collision detection
#define COLLISION_LEFT 0x01
#define COLLISION_RIGHT 0x02
#define COLLISION_TOP 0x04
#define COLLISION_BOTTOM 0x08

namespace png {
	
	const float GRID_SIZE = 0.5f; // size of grey square

	void physicsSystem::update() {
		
		//std::cout << "---- phy sys update ----" << std::endl;
		

		// draw 4 grey squares below for snapping testing
		Renderer::DrawSquare(Vec2{ 0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ 0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);


		// current mouse position
		double mouseX, mouseY;
		InputHandler::getMousePosition(mouseX, mouseY);
		// print test the mouse position
		//std::cout << mouseX << std::endl; //(0 left, 1640 right)
		//std::cout << mouseY << std::endl; //(0 top, 900 bottom)

		// Screen dimensions
		const float screenWidth = 1640.0f;
		const float screenHeight = 980.0f;

		// Convert mouse position to normalized coordinates
		float normalizedX = (static_cast<float>(mouseX) / (screenWidth / 2.0f)) - 1.0f;
		float normalizedY = ((screenHeight - static_cast<float>(mouseY)) / (screenHeight / 2.0f) - 1.0f);

		normalizedX *= 4.0f;
		normalizedY *= 2.24f;
		// print test
		//std::cout << "MousePos X : " << normalizedX << " | Y: " << normalizedY << std::endl;
		// a square to move around
		// Position and scale of the blue square
		static Vec2 blueSquarePos = Vec2{ 0.5f, 0.5f };
		Vec2 blueSquareScale = Vec2{ 0.5f, 0.5f };

		static bool isDragging = false;

		// ------------------------ for testing ------------------------
		if ((normalizedX > (blueSquarePos.x - (blueSquareScale.x / 2))) &&
			(normalizedX < (blueSquarePos.x + (blueSquareScale.x / 2)))) {

			//std::cout << "Inside X , ";
		}

		if ((normalizedY > (blueSquarePos.y - (blueSquareScale.y / 2))) &&
			(normalizedY < (blueSquarePos.y + (blueSquareScale.y / 2)))) {

			//std::cout << "Inside Y ";
		}
		std::cout << std::endl;

		/*if ((normalizedY > blueSquarePos.y - blueSquareScale.y / 2) &&
			(normalizedY < blueSquarePos.y + blueSquareScale.y / 2)) {

			std::cout << "inside the blue square Y coordinate" << std::endl;
		}*/

		// ---------------------- end for testing -------------------------



		if ((normalizedX > (blueSquarePos.x - (blueSquareScale.x / 2))) &&
			(normalizedX < (blueSquarePos.x + (blueSquareScale.x / 2))) &&
			(normalizedY > (blueSquarePos.y - (blueSquareScale.y / 2))) &&
			(normalizedY < (blueSquarePos.y + (blueSquareScale.y / 2)))) {

			//std::cout << "inside the blue square" << std::endl;

			// Check if the left mouse button is pressed
			if (InputHandler::m_isLeftButtonPressed) {
				//std::cout << "testing mouse click in system." << std::endl;
				isDragging = true;
			}
			
		}
		

		if (isDragging) {
			//std::cout << "is dragging" << std::endl;

			if (!InputHandler::m_isLeftButtonPressed) {
				isDragging = false;
				//hasMoved = true;
			}


			// Perform collision detection
			/*
			int collisionFlag = CheckInstanceBinaryMapCollision(blueSquarePos.x, blueSquarePos.y, 
																blueSquareScale.x, blueSquareScale.y);
			if (collisionFlag) {
				//std::cout << "Collision detected!" << std::endl;
			}

			SnapToCell(&blueSquarePos.x);
			SnapToCell(&blueSquarePos.y);

			*/
			else {
				blueSquarePos.x = normalizedX;
				blueSquarePos.y = normalizedY;
				
			}
		}
		
		Renderer::DrawSquare(blueSquarePos, 0.0f, blueSquareScale, 0.f, 0.f, 1.f);
		
		
		//hasMoved = false;

		//else {

			// Snap to the nearest grid when dragging ends


			// normalised coordinate for snapping
			//std::cout << "Snapped to position: (" << blueSquarePos.x << ", " << blueSquarePos.y << ")\n";
		//}
		// update blue square position
		
		
		

	}
	
	

	/*--------------------------------------------------------------------------------------*/
	// Function to snap a coordinate to the center of the nearest grid cell
	/*Snaps a coordinate to the center of a grid cell.
	It does so by casting the floating - point value to an integer and adding 0.5f, 
	centering it within the nearest cell.
	*/
	void SnapToCell(float* coordinate) {
		/*
		*coordinate = static_cast<int>(*coordinate) + 0.5f; // Snaps to the center
		* 
		*/
	}

	// Function to check for collisions based on the object's position and size
	int CheckInstanceBinaryMapCollision(float PosX, float PosY, float scaleX, float scaleY) {
		int Flag = 0;
		/*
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
		*/
		return Flag;
	}

	bool GetCell(float posX, float posY)
	{
		/*
		// Define the four grey squares
		float gridSize = 0.5f; // Size of each grey square
		Vec2 greySquares[4] = {
			Vec2(0.26f, 0.26f),  // Top-right
			Vec2(-0.26f, 0.26f), // Top-left
			Vec2(-0.26f, -0.26f),// Bottom-left
			Vec2(0.26f, -0.26f)  // Bottom-right
		};

		// Check if the object's position falls within one of the grey squares
		for (int i = 0; i < 4; i++) {
			if (posX > greySquares[i].x - gridSize / 2 && posX < greySquares[i].x + gridSize / 2 &&
				posY > greySquares[i].y - gridSize / 2 && posY < greySquares[i].y + gridSize / 2) {
				return true;
			}
		}

		return false; // Not colliding with any grey square
		*/
		return false;
	}

	// testing
	void testPhysics() {
	
		//std::cout << "enters test physics" << std::endl;

		// testing the hotspot collision manually cuz my mouse click got problem!
		
		// Position and scale of the blue square
		//Vec2 blueSquarePos = Vec2{ -1.0f, -1.0f }; // bottom left
		//Vec2 blueSquareScale = Vec2{ 0.5f, 0.5f };
		
		// Simulate movement from left to right and bottom to top
		for (float x = -1.0f; x <= 1.0f; x += 0.1f) {
			for (float y = -1.0f; y <= 1.0f; y += 0.1f) {
				/*
				blueSquarePos.x = x;
				blueSquarePos.y = y;

				// Perform collision detection
				int collisionFlag = CheckInstanceBinaryMapCollision(blueSquarePos.x, blueSquarePos.y, 
																	blueSquareScale.x, blueSquareScale.y);

				// Output collision result
				if (collisionFlag) {
					//std::cout << "Collision detected at position: (" << blueSquarePos.x << ", " << blueSquarePos.y << ")" << std::endl;
				}
				else {
					//std::cout << "No collision at position: (" << blueSquarePos.x << ", " << blueSquarePos.y << ")" << std::endl;
				}

				*/ // remove this end call

				// Draw the blue square and grey squares
				/*
				Renderer::DrawSquare(blueSquarePos, 0.0f, blueSquareScale, 0.0f, 0.0f, 1.0f);
				Renderer::DrawSquare(Vec2{ 0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
				Renderer::DrawSquare(Vec2{ -0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
				Renderer::DrawSquare(Vec2{ -0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
				Renderer::DrawSquare(Vec2{ 0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
				*/
				
			} // for loop
		} // for loop

	} // end test physics



} // end png

