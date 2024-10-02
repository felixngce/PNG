#pragma once

#include "System.h"
#include "Vector2D.h"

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

    int CheckInstanceBinaryMapCollision(float PosX, float PosY, float scaleX, float scaleY);

    bool GetCell(float posX, float posY);

	float CalculateDistance(float x1, float y1, float x2, float y2);

	void SnapToNearestCell(Vector2DType& blueSquarePos);
   


}