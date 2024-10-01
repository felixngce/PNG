#pragma once

#include "System.h"

//Temp
#include <vector>
#include <string>
#include <iostream>
#include <math.h>



namespace png {

	
	class physicsSystem {
	public:
		void update();
	private:
		
	};

    void SnapToGrid(float& x, float& y);

    void SnapToCell(float* coordinate);

    int CheckInstanceBinaryMapCollision(float PosX, float PosY, float scaleX, float scaleY);

    bool GetCell(float posX, float posY);

    void testPhysics();

	float CalculateDistance(float x1, float y1, float x2, float y2);

	void SnapToNearestCell(float* posX, float* posY);
    /*
   
    */


}