/* Start Header
*****************************************************************/
/*!
\file Assets.cpp
\author Yuen Harriman, harriman.yuen@digipen.edu (70%)
		Felix Ng Chin Ee, f.ng@digipen.edu, 2301432 (30%)
\par f.ng@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for
managing all assets

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Assets.h"
#include "Rendering.h"
namespace png {
	void assetsBaseType::setID(assetsIDType newID) {
		assetsID = newID;
		return;
	}

	const assetsIDType& assetsBaseType::getID() {
		return assetsID;
	}

	void assetsManagerType::init() {
		//Should init all assets from file
		//Will be doing manual adding of assets here for now

		//Meshes
		this->createAssetsType<assetsType<meshType>>();
		this->createAssetsType<assetsType<shaderType>>();

		//this->setAsset<meshType>("squareMesh", renderingSystemType::createSquareMesh());
		return;
	}
}