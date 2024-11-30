#pragma once
#include "rendering.h"
#include "Transformation.h"
#include "Factory.h"
#include "Assets.h"
#include "Logic.h"
#include "InputLogic.h"
#include "Audio.h"
#include "Animation.h"

namespace png {

	class systemManagerType {
	public:
		systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf);
		const signatureType& getSignature(systemIDType);

		void init();
		void update();
		void terminate();


	private:
		//renderingSystemType renderingSystem;
		std::unique_ptr<renderingSystemType> renderingSystem;
		std::unique_ptr<inputLogicSystemType> inputLogicSystem;
		//Make a base class, 
		// 
		//std::unique_ptr<LogicSystemType> editorLogicSystem;
		transformationSystemType transformationSystem;
		logicSystemType logicSystem;
		audioSystemType audioSystem;
		animationSystemType animationSystem;
	};
}