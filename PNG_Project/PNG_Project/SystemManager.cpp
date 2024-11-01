#include "SystemManager.h"

namespace png {
	systemManagerType::systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : renderingSystem{ factoryRf, assetsManagerRf }, transformationSystem{factoryRf} {}

	void systemManagerType::init() {
		/*physicsSystem.init();
		logicSystem.init();
		animationSystem.init();*/
		renderingSystem.init();
		transformationSystem.init();
	}

	void systemManagerType::update() {
		//physicsSystem.update();
		//logicSystem.update();
		//animationSystem.update();
		
		transformationSystem.update();
		renderingSystem.update();
		return;
	}

	void systemManagerType::terminate() {
		transformationSystem.terminate();
		renderingSystem.terminate();
		//animtationSystem.terminate();
		//logicSystem.terminate();
		//physicsSystem.terminate();
		return;
	}

	const signatureType& systemManagerType::getSignature(systemIDType systemID) {
		switch (systemID)
		{
		case systemIDType::renderingSysID:
			return renderingSystem.getSignature();
		case systemIDType::transformationSysID:
			return transformationSystem.getSignature();
		case systemIDType::physicsSysID:
			//return physicsSystem.getSignature();
		case systemIDType::logicSysID:
			//return logicSystem.getSignature();
		case systemIDType::animationSysID:
			//return animation.getSignature();
		default:
			break;
		}
	}
}