#include "Physics.h"
#include "Drawing.h"
#include "Matrix3x3.h"
#include "InputHandler.h"

#include <iostream>;
//#include "Vector2D.h"

// snapping function is here
// ;;

namespace png {
	

	void physicsSystem::update() {
		
		//std::cout << "---- phy sys update ----" << std::endl;
		
		/*********** test the snapping here **********/

		// window size 1640 x 980
		// draw 4 grey squares below for snapping testing
		Renderer::DrawSquare(Vec2{ 0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ 0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);



		// current mouse position
		double mouseX, mouseY;
		InputHandler::getMousePosition(mouseX, mouseY);

		/*
		xaxis:
		-1: 820px
		0: 0px
		1: 820px

		yaxis:
		-1: -490px
		0: 0px
		1: 490px

		*/

		// Screen dimensions
		const float screenWidth = 1640.0f;
		const float screenHeight = 980.0f;

		// Convert to world coordinates
		//float worldX = (static_cast<float>(mouseX) / (screenWidth / 2.0f)) - 1.0f;  // Map mouseX to [-1, 1]
		//float worldY = 1.0f - (static_cast<float>(mouseY) / (screenHeight / 2.0f)); // Map mouseY to [-1, 1]

		// Convert mouse position to normalized coordinates
		float normalizedX = (static_cast<float>(mouseX) / (screenWidth / 2.0f)) - 1.0f; // Maps 0-1640 to -1 to 1
		float normalizedY = 1.0f - (static_cast<float>(mouseY) / (screenHeight / 2.0f)); // Maps 0-980 to -1 to 1

		// Position and scale of the blue square
		static Vec2 blueSquarePos = Vec2{ 0.0f, 0.0f }; // Initialize
		Vec2 blueSquareScale = Vec2{ 0.5f, 0.5f };

		// a square to move around
		//Vec2 squarePos = Vec2{ 0.f, 0.f };
		//Vec2 squarePos = Vec2{ worldX, worldY };
		//Vec2 squareScale = Vec2{ 0.5f, 0.5f };
		Renderer::DrawSquare(blueSquarePos, 0.0f, blueSquareScale, 0.0f, 0.0f, 1.0f);


		
		
		bool isDragging = false;


		if ((normalizedX > blueSquarePos.x - blueSquareScale.x / 2) &&
			(normalizedX < blueSquarePos.x + blueSquareScale.x / 2) &&
			(normalizedY > blueSquarePos.y - blueSquareScale.y / 2) &&
			(normalizedY < blueSquarePos.y + blueSquareScale.y / 2)) {

			std::cout << "inside the blue square" << std::endl;

			// Check if the left mouse button is pressed
			if (InputHandler::m_isLeftButtonPressed) {
				std::cout << "testing mouse click in system." << std::endl;

				// Check if the mouse is within the bounds of the square
				//{
				isDragging = true;
				std::cout << "Dragging started." << std::endl;
				//}

				// If dragging, update the square position with mouse movement

				/*
				if (isDragging) {
					squarePos.x = static_cast<float>(mouseX);
					squarePos.y = static_cast<float>(mouseY);
				}
				*/

			}
			else {
				isDragging = false;
				std::cout << "Dragging ended." << std::endl;
			}
		}
		// Handle releasing the mouse button
		

		// update blue square position
		Renderer::DrawSquare(blueSquarePos, 0.0f, blueSquareScale, 0.f, 0.f, 1.f);
		
		


	}

	/*
	// Constructor for Grid
	Grid::Grid(float size, int r, int c) : cellSize(size), rows(r), cols(c) {}

	// Snap an object's position to the nearest grid cell
	void Grid::SnapToGrid(float& posX, float& posY) {
		posX = std::round(posX / cellSize) * cellSize;
		posY = std::round(posY / cellSize) * cellSize;
	}

	// Constructor for PhysicsObject
	PhysicsObject::PhysicsObject(float x, float y, float w, float h)
		: posX(x), posY(y), width(w), height(h) {}

	// Constructor for PhysicsComponent
	PhysicsComponent::PhysicsComponent(Grid* g) : grid(g) {}

	// Snaps the object to the grid
	void PhysicsComponent::SnapObjectToGrid(PhysicsObject& obj) {
		grid->SnapToGrid(obj.posX, obj.posY);
	}

	// Updates the physics of the object (including snapping logic)
	void PhysicsComponent::UpdatePhysics(PhysicsObject& obj) {
		// Here, other physics like velocity, gravity, or collision could be applied
		SnapObjectToGrid(obj);  // After physics updates, snap to the grid
	}
	*/


	






}

// print if got collide or never


// input mouse to object collision

// Do the snapping. Clamping hotspot

