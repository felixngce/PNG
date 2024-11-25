#pragma once
#include "rendering.h"
#include "Transformation.h"
#include "Factory.h"
#include "Assets.h"
#include "Logic.h"
#include "Audio.h"

namespace png {

	class systemManagerType {
	public:
		systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf);
		const signatureType& getSignature(systemIDType);

		void init();
		void update();
		void terminate();


	private:
		renderingSystemType renderingSystem;
		transformationSystemType transformationSystem;
		logicSystemType logicSystem;
		audioSystemType audioSystem;
	};
}