#pragma once

#include "System.h"

//Temp
#include <vector>
#include <string>
#include <iostream>
#include <math.h>



namespace png {

	
	class physicsSystem : public engineSystemType {
	public:
		void update() override;
		//The core function that update the core item
	private:
		//The core item like entity etc..
	};

	//Other helper function

    /*
    // Grid class that handles grid-related operations
    class Grid : public engineSystem {
    public:
        float cellSize; // Size of each grid cell
        int rows, cols; // Dimensions of the grid

        Grid(float size, int r, int c);  // Constructor

        // Method to snap a position to the nearest grid cell
        void SnapToGrid(float& posX, float& posY);
    };

    // Base class for physics-enabled objects
    class PhysicsObject : public engineSystem {
    public:
        float posX, posY;  // Position of the object
        float width, height;  // Size of the object

        PhysicsObject(float x, float y, float w, float h);  // Constructor

        // Virtual method for updating the object
        virtual void Update() = 0;
    };

    // PhysicsComponent class that manages physics updates and snapping
    class PhysicsComponent : public engineSystem {
    public:
        Grid* grid;  // Pointer to the grid system

        PhysicsComponent(Grid* g);  // Constructor

        // Method to snap an object to the grid
        void SnapObjectToGrid(PhysicsObject& obj);

        // Method to update the physics for the object
        void UpdatePhysics(PhysicsObject& obj);
    };
    */


    // testing the snapping
    
}