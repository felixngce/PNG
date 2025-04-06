/*!************************************************************************
\file   Controller.cpp
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   24/01/2025

\brief
This file defines the animation controller class, which consist of ctor, dtor and state
machine related functions.
**************************************************************************/

#include "Controller.h"
#include <functional>

namespace png {

	controllerType::controllerType(controllerAssetType cat) 
		: name{ cat.controllerName }, entryState{ cat.entryState }, elapsedTime{ 0.0f }, isReverseLooped(false) {
		for (auto& state : cat.states) {
			states.push_back(state);
			if (state.name == entryState)
				this->currentState = state;
		}

	}

	void controllerType::update(float dt, assetsManagerType& assetsManager, factoryType& componentFactory, entityType entityID) {
		bool clipEnded = false;
		if (!componentFactory.hasComponent<animatorComponentType>(entityID)) {
			return;
		}
		animatorComponentType animatorComp = componentFactory.getComponentData<animatorComponentType>(entityID);

		if (!animatorComp.toPlay) {
			return;
		}

		//std::cout << currentState.animationClip << std::endl;
		animationClipAssetType currClipData = assetsManager.getAsset<animationClipAssetType>(currentState.animationClip);
		spriteSheetType currSSData = assetsManager.getAsset<spriteSheetType>(currClipData.spriteSheetName);
		if (elapsedTime == 0.0f) {
			spriteSheetComponentType ssComp{};
			ssComp.spriteSheetName = currSSData.spriteSheetName;
			ssComp.spriteSheetID = 0; // First frame, or choose proper default
			ssComp.hasEnded = false;
			componentFactory.setComponent<spriteSheetComponentType>(entityID, ssComp);
		}
		if (currClipData.spriteSheetName == "Cracked_Tile_SS") {
			std::cout << "EplasedTime: " << elapsedTime << std::endl;
		}

		if (isReverseLooped)
			elapsedTime -= dt;
		else
			elapsedTime += dt;
		float normalizedTime = (currClipData.duration > 0.0f) ? (elapsedTime / currClipData.duration) : 0.0f;
		normalizedTime = std::clamp(normalizedTime, 0.0f, 1.0f);
		// Check Transitions
		bool transitionFound = false;
		std::string nextState;
		for (auto& transition : currentState.transitions) {
			if (normalizedTime >= (transition.exitTime / currClipData.duration)) {
				bool conditionsMet = true;
				//for (auto& condition : transition.conditions) {
				//	if (condition.comparison == "greater") {
				//		if (condition.parameter == "normalizedTime") {
				//			if (normalizedTime <= std::stof(condition.value)) {
				//				conditionsMet = false;
				//				break;
				//			}
				//		}
				//	}
				//}
				if (conditionsMet) {
					transitionFound = true;
					nextState = transition.toState;
					break;
				}
			}
		}

		if (transitionFound) {
			for (auto& state : states) {
				if (state.name == nextState) {
					currentState = state;
					elapsedTime = 0.0f;
					break;
				}
			}
		}

		if (currentState.loop == 1) {
			if (elapsedTime > currClipData.duration) {
				elapsedTime = fmod(elapsedTime, currClipData.duration);
			}
		}
		else if (currentState.loop == 2) {

			if (!isReverseLooped) {
				if (elapsedTime > currClipData.duration) {
					elapsedTime = currClipData.duration - (elapsedTime - currClipData.duration);
					isReverseLooped = true;
				}
			}
			else if(isReverseLooped){
				if (elapsedTime < 0.0f) {
					elapsedTime = -elapsedTime;
					isReverseLooped = false;
				}
			}
		}

		else {
			if (elapsedTime >= currClipData.duration) {
				elapsedTime = currClipData.duration;
				clipEnded = true;
			}
		}

		for (auto& sprite : currClipData.spriteMap) {
			int ssID = sprite.first;
			std::pair<float, float> startEnd = sprite.second;
			constexpr float EPSILON = 0.0001f;

			if (elapsedTime >= startEnd.first - EPSILON && elapsedTime <= startEnd.second + EPSILON) {
				
				//Set spritesheet index
				spriteSheetComponentType ssComp{};
				ssComp.spriteSheetName = currSSData.spriteSheetName;
				ssComp.spriteSheetID = ssID;
				ssComp.hasEnded = clipEnded;
				componentFactory.setComponent<spriteSheetComponentType>(entityID, ssComp);
				if (currClipData.spriteSheetName == "Cracked_Tile_SS") {
					if(clipEnded)
					std::cout << "Clip Ended: " << clipEnded << std::endl;
				}
			}
		}
		
		if (!animatorComp.toPlay && clipEnded && currentState.loop == 0) {
			animatorComponentType animatorComp{};
			//animatorComp.toPlay = false;
			//componentFactory.setComponent<animatorComponentType>(entityID, animatorComp);
		}

		//for (auto& state : states) {
		//	std::cout << "State: " << state.name << std::endl;
		//}
	}


	//void controllerType::deserializeController(std::string filename) {
	//	rapidjson::Document document{};

	//}
}