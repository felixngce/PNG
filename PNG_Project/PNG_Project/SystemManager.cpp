#include "SystemManager.h"
#include <chrono>

#include "Audio.h"
using Clock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<Clock>;
namespace png {
	systemManagerType::systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : renderingSystem{ factoryRf, assetsManagerRf },
		transformationSystem{ factoryRf, assetsManagerRf }, audioSystem{ factoryRf, assetsManagerRf } {}
	double measureTime(std::function<void()> systemFunction) {
		
		auto start = Clock::now();
		systemFunction(); // Run the system's function
		auto end = Clock::now();
		std::chrono::duration<double, std::milli> duration = end - start;
		return duration.count(); // Time in milliseconds
	}
	void systemManagerType::init() {
		/*physicsSystem.init();
		logicSystem.init();
		animationSystem.init();*/
		audioSystem.init();
		renderingSystem.init();
		transformationSystem.init();
		// audio init
		//audioEngine::init(assetsManagerRf);
	}

	void systemManagerType::update() {
		audioSystem.update();

		//physicsSystem.update();
		//logicSystem.update();
		//animationSystem.update();
		//double renderingTime = measureTime([this]() {renderingSystem.update(); });
		//double transformationTime = measureTime([this]() {transformationSystem.update(); });
		//std::cout << "Render Time: " << renderingTime << " ms\n";
		//std::cout << "xform Time: " << transformationTime << " ms\n";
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

		audioSystem.terminate();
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