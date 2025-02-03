#include "Controller.h"
#include "Assets.h"
/*!************************************************************************
\file   Controller.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   24/01/2025

\brief
This file defines the animation controller class, which consist of ctor, dtor and state
machine related functions.
**************************************************************************/
namespace png {

	class controllerClassType {
	public:
		controllerClassType(assetsManagerType assetsManager, std::string name) {
			controller = assetsManager.getAsset<controllerType>(name);
		}
		~controllerClassType() = default;

	private:
		controllerType controller;
	};



	//void controllerType::deserializeController(std::string filename) {
	//	rapidjson::Document document{};

	//}
}