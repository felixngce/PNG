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

    //void SnapToGrid(float& x, float& y);

    void SnapToCell(float* coordinate);

    int CheckInstanceBinaryMapCollision(float PosX, float PosY, float scaleX, float scaleY);

    bool GetCell(float posX, float posY);

    void testPhysics();


    /*
   
    */


}