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