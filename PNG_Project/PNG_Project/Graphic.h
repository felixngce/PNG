#pragma once

#include "System.h"

//File for any randering, graphic, drawing related class/ function
//Should seperate into smaller .cpp file under graphic folder, like one file for sprite, one for graphics system etc..
//Depend on how yall learn in your graphic module

//Graphic System (inherent from engineSystem)

namespace png {
	class graphicsSystem : public engineSystemType {
		void init() override;
		void update() override;
	};
}

