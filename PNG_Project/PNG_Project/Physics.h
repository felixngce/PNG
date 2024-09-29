#pragma once

#include "System.h"

//Temp
#include <vector>
#include <string>
#include <iostream>



namespace png {

	
	class physicsSystem : public engineSystem {
	public:
		void update() override;
		//The core function that update the core item
	private:
		//The core item like entity etc..
	};

	//Other helper function

}