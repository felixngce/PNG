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

		// draw 4 grey squares below for snapping testing
		Renderer::DrawSquare(Vec2{ 0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, 0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ -0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);
		Renderer::DrawSquare(Vec2{ 0.26, -0.26f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.8f, 0.8f, 0.8f);

		// a square to move around
		Renderer::DrawSquare(Vec2{ 1.f, 0.f }, 0.0f, Vec2{ 0.5f, 0.5f }, 0.f, 0.f, 1.f);

		Vec2 squarePos = Vec2{ 1.f, 0.f };
		Vec2 squareScale = Vec2{ 0.5f, 0.5f };
		bool isDragging = false;

		// current mouse position
		double mouseX, mouseY;
		InputHandler::getMousePosition(mouseX, mouseY); 

		// Check if the left mouse button is pressed
		//if (GLFW_MOUSE_BUTTON_LEFT) {

			// Check if the mouse is within the bounds of the square
			if (mouseX > squarePos.x - squareScale.x / 2 && 
				mouseX < squarePos.x + squareScale.x / 2 &&
				mouseY > squarePos.y - squareScale.y / 2 && 
				mouseY < squarePos.y + squareScale.y / 2) {
				isDragging = true;
				std::cout << "Dragging started." << std::endl;
			}

			// If dragging, update the square position with mouse movement
			if (isDragging) {
				squarePos.x = static_cast<float>(mouseX);
				squarePos.y = static_cast<float>(mouseY);
			}
		//}
		// Handle releasing the mouse button
		//else if (GLFW_PRESS) {
			isDragging = false;
			//std::cout << "Dragging ended." << std::endl;
		//}

		// update blue square position
		Renderer::DrawSquare(squarePos, 0.0f, squareScale, 0.f, 0.f, 1.f);
		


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

