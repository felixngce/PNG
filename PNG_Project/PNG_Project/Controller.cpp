/*!************************************************************************
\file   Controller.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   24/01/2025

\brief
This file defines the animation controller class, which consist of ctor, dtor and state
machine related functions.
**************************************************************************/

#include "Controller.h"
#include "Assets.h"

namespace png {

	controllerType::controllerType(controllerAssetType cat) 
		: name{ cat.controllerName }, currState{ cat.entryState }, entryState{cat.entryState} {
	}




	//void controllerType::deserializeController(std::string filename) {
	//	rapidjson::Document document{};

	//}
}