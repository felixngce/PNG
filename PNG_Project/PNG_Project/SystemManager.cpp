/* Start Header
*****************************************************************/
/*!
\file	SystemManager.cpp
\author	Harriman Yuen, 2301447, harriman.yuen
		Yu XiaoTing, 2301512, xiaoting.yu
		Sherrayne Chloe Tay, 2301525, tay.h
		Gabriel Peh, 2301454, peh.j
		Felix Ng Chin Ee, 2301432, f.ng
		Soo En Serene, 2301500, s.enserene
\par	harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu, tay.h@digipen.edu,
		peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date	30/11/2024
\
\brief This contains definitions and implementations of classes and
functions as well as the calling of other functions for system manager.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file headers
#include "SystemManager.h"
#include "InputLogic.h"

#include "Audio.h"
#include "CurrentContext.h"


namespace png {
	systemManagerType::systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf, sceneManagerType& sceneManagerRf) : 	 
		transformationSystem{factoryRf, assetsManagerRf}, 

		audioSystem{ factoryRf, assetsManagerRf },
		logicSystem{factoryRf, assetsManagerRf, sceneManagerRf, audioSystem },
		animationSystem{factoryRf, assetsManagerRf, sceneManagerRf } {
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
		//!!For any system that requires time, ensure to use the loop that sychonize fixed DT and actual DT (Example usage in logic system)

		currentContextType& currentContext = currentContextType::getInstance();
		double time{};
		std::string str;

		time = currentContext.getFPSControl().measureTime([this]() {inputLogicSystem->update(); });
#ifdef ENABLE_EDITOR

		str = "Input Logic System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

#endif
		for (int step{}; step < currentContext.getFPSControl().noOfSteps; ++step) {
			time = currentContext.getSceneContext().currState() == testSceneStateType::kPlay ? currentContext.getFPSControl().measureTime([this]() {logicSystem.update(); }) : 0;
		}
#ifdef ENABLE_EDITOR

		str = "Logic System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

#endif

		time = currentContext.getFPSControl().measureTime([this]() {transformationSystem.update(); });
#ifdef ENABLE_EDITOR
		str = "Transformation System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);
#else

#endif
		for (int step{}; step < currentContext.getFPSControl().noOfSteps; ++step) {
			if (step == currentContext.getFPSControl().noOfSteps - 1) {
			}
			time = currentContext.getSceneContext().currState() == testSceneStateType::kPlay ? currentContext.getFPSControl().measureTime([this]() {animationSystem.update(); }) : 0;
			//time = currentContext.getFPSControl().measureTime([this]() {animationSystem.update(); });
		}
#ifdef ENABLE_EDITOR

		str = "Animation System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);
#endif
		time = currentContext.getFPSControl().measureTime([this]() {renderingSystem->update(); });
#ifdef ENABLE_EDITOR

		str = "Rendering System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);

#endif
		time = currentContext.getFPSControl().measureTime([this]() {audioSystem.update(); });
		//time = currentContext.getSceneContext().currState() == testSceneStateType::kPlay ? measureTime([this]() {audioSystem.update(); }) : 0;
		//if (currentContext.getSceneContext().currState() == testSceneStateType::kPlay) {

		//}
#ifdef ENABLE_EDITOR

		str = "Audio System time/frame: " + std::to_string(time);
		pngDebug::output(str, 255, 255, 255);
#else

#endif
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
