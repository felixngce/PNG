#pragma once

#include "System.h"

//Temp
#include <vector>
#include <string>
#include <iostream>


//Write the class for collision data for any objects, the detection function for collision, the resolution function for collision
//Like GIT i guess...

namespace png {

	//Class for the collision object (This might change when we try to implement the ECS system)
	
	class physicsSystem : public engineSystemType {
	public:
		void update() override;
		//The core function that update the core item
	private:
		//The core item like entity etc..
	};

	//Other helper function

}