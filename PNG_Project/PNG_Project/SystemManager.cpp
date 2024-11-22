#include "SystemManager.h"

#include <chrono>

#include "Audio.h"
#include "CurrentContext.h"
using Clock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<Clock>;
namespace png {
	systemManagerType::systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : 
		renderingSystem{ factoryRf, assetsManagerRf }, 
		transformationSystem{factoryRf, assetsManagerRf}, 
		logicSystem{factoryRf}{}

	double measureTime(std::function<void()> systemFunction) {
		
		auto start = Clock::now();
		systemFunction(); // Run the system's function
		auto end = Clock::now();
		std::chrono::duration<double, std::milli> duration = end - start;
		return duration.count(); // Time in milliseconds
	}
	void systemManagerType::init() {
		//physicsSystem.init();
		logicSystem.init();
		//animationSystem.init();
		renderingSystem.init();
		transformationSystem.init();
		// audio init
		audioEngine::init();
	}

	void systemManagerType::update() {
		currentContextType& currentContext = currentContextType::getInstance();
		//if (currentContext.getSceneContext().stop) physicsSystem.update();
		//if (currentContext.getSceneContext().stop) animationSystem.update();
		//double renderingTime = measureTime([this]() {renderingSystem.update(); });
		//double transformationTime = measureTime([this]() {transformationSystem.update(); });
		//std::cout << "Render Time: " << renderingTime << " ms\n";
		//std::cout << "xform Time: " << transformationTime << " ms\n";
		if ((currentContext.getSceneContext().currState() == testSceneStateType::kPlay)) logicSystem.update();
		transformationSystem.update();
		renderingSystem.update();
		if ((currentContext.getSceneContext().currState() == testSceneStateType::kPlay)) audioEngine::update();
		return;
	}

	void systemManagerType::terminate() {
		audioEngine::terminate();
		transformationSystem.terminate();
		renderingSystem.terminate();
		//animtationSystem.terminate();
		logicSystem.terminate();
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
			return logicSystem.getSignature();
		case systemIDType::animationSysID:
			//return animation.getSignature();
		default:
			break;
		}
	}
}