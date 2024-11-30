#include "SystemManager.h"
#include "InputLogic.h"
#include <chrono>

#include "Audio.h"
#include "CurrentContext.h"
using Clock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<Clock>;
namespace png {
	systemManagerType::systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : 	 
		transformationSystem{factoryRf, assetsManagerRf}, 

		audioSystem{ factoryRf, assetsManagerRf },
		logicSystem{factoryRf, assetsManagerRf},
		animationSystem{factoryRf, assetsManagerRf } {
		#ifdef ENABLE_EDITOR
			renderingSystem = std::make_unique<editorRenderingSystemType>(factoryRf, assetsManagerRf);
			inputLogicSystem = std::make_unique<editorInputLogicSystemType>(factoryRf);
			std::cout << "Editor Mode" << std::endl;
		#else
			renderingSystem = std::make_unique<renderingSystemType>(factoryRf, assetsManagerRf);
			inputLogicSystem = std::make_unique<inputLogicSystemType>(factoryRf);
			std::cout << "Game Runtime Mode" << std::endl;
		#endif
	}

	
	double measureTime(std::function<void()> systemFunction) {
		
		auto start = Clock::now();
		systemFunction(); // Run the system's function
		auto end = Clock::now();
		std::chrono::duration<double, std::milli> duration = end - start;
		return duration.count(); // Time in milliseconds
	}
	void systemManagerType::init() {
		//physicsSystem.init();
		inputLogicSystem->init();
		logicSystem.init();
		//animationSystem.init();
		renderingSystem->init();
		audioSystem.init();
		transformationSystem.init();
		animationSystem.init();
		// audio init
		//audioEngine::init(assetsManagerRf);
	}

	void systemManagerType::update() {
		currentContextType& currentContext = currentContextType::getInstance();
		double time{};
		std::string str;

		time = measureTime([this]() {inputLogicSystem->update(); });
		str = "Input Logic System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		time = currentContext.getSceneContext().currState() == testSceneStateType::kPlay ? measureTime([this]() {logicSystem.update(); }) : 0;
		str = "Logic System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		time = measureTime([this]() {transformationSystem.update(); });
		str = "Transformation System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		time = measureTime([this]() {animationSystem.update(); });
		str = "Transformation System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		time = measureTime([this]() {renderingSystem->update(); });
		str = "Rendering System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		time = currentContext.getSceneContext().currState() == testSceneStateType::kPlay ? measureTime([this]() {audioSystem.update(); }) : 0;
		str = "Audio System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

		//physicsSystem.update();
		//animationSystem.update();
		//double inputLogicTime = measureTime([this]() {inputLogicSystem->update(); });
		//double logicTime = measureTime([this]() {logicSystem.update(); });
		//double renderingTime = measureTime([this]() {renderingSystem->update(); });
		//double transformationTime = measureTime([this]() {transformationSystem.update(); });
		//double audioTime = measureTime([this]() {audioEngine::update(); });


		/*str = "Editor Input Logic System time/frame: ";
		str += std::to_string(inputLogicTime);
		pngDebug::output(str, 255, 255, 255);

		str = "Logic System time/frame: ";
		str += std::to_string(logicTime);*/

		

		////physicsSystem.update();
		////animationSystem.update();
		//double logicTime = measureTime([this]() {logicSystem.update(); });
		//double transformationTime = measureTime([this]() {transformationSystem.update(); });
		//double renderingTime = measureTime([this]() {renderingSystem.update(); });
		//double audioTime = measureTime([this]() {	audioSystem.update();});
		//std::string str = "Logic System time/frame: ";
		//str += std::to_string(logicTime);
		//pngDebug::output(str, 255, 255, 255);

		//str = "Rendering System time/frame: ";
		//str += std::to_string(renderingTime);
		//pngDebug::output(str, 255, 255, 255);

		//str = "Transformation System time/frame: ";
		//str += std::to_string(transformationTime);
		//pngDebug::output(str, 255, 255, 255);

		//str = "Audio System time/frame: ";
		//str += std::to_string(audioTime);
		//pngDebug::output(str, 255, 255, 255);

		////std::cout << "Render Time: " << renderingTime << " ms\n";
		////std::cout << "xform Time: " << transformationTime << " ms\n";
		//if ((currentContext.getSceneContext().currState() == testSceneStateType::kPlay)) logicSystem.update();
		//transformationSystem.update();
		//renderingSystem.update();
		//if ((currentContext.getSceneContext().currState() == testSceneStateType::kPlay)) audioSystem.update();
		return;
	}

	void systemManagerType::terminate() {
		//audioEngine::terminate();
		transformationSystem.terminate();
		animationSystem.terminate();
		renderingSystem->terminate();
		//animtationSystem.terminate();
		logicSystem.terminate();
		inputLogicSystem->terminate();
		//physicsSystem.terminate();

		audioSystem.terminate();
		return;
	}

	const signatureType systemManagerType::getSignature(systemIDType systemID) {
		switch (systemID)
		{
		case systemIDType::renderingSysID:
			return renderingSystem->getSignature();
		case systemIDType::transformationSysID:
			return transformationSystem.getSignature();
		//case systemIDType::physicsSysID:
			//return physicsSystem.getSignature();
		case systemIDType::logicSysID:
			return logicSystem.getSignature();
		case systemIDType::animationSysID:
			return animationSystem.getSignature();
		default:
			break;
		}
		return 0;
	}
}