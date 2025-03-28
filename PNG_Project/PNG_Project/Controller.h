#pragma once


/*!************************************************************************
\file   Controller.h
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   24/01/2025

\brief
This file declares the animation controller class
**************************************************************************/

#include <vector>
#include <memory>
#include <typeindex>
#include <utility>
#include <string>
#include "Vector2D.h"
#include "Assets.h"

namespace png {
	class assetsManagerType;
	struct parameterControllerType {
		std::string name;
		std::string type;
		std::string defaultValue;
	};
	struct conditionsControllerType {
		std::string parameter;
		std::string comparison;
		std::string value;
	};
	struct transitionControllerType {
		std::string toState;
		std::vector<conditionsControllerType> conditions;
		float exitTime;
		float transitionDuration;
	};

	struct stateControllerType {
		std::string name;
		std::string animationClip;
		int loop;
		std::vector<transitionControllerType> transitions;
		Vector2DType position;
	};


	class controllerType{
	public:
		
		//Controller specific functions
		controllerType(controllerAssetType cat);
		~controllerType() = default;

		void update(float dt, assetsManagerType& assetsManager, factoryType& componentFactory, entityType entityID);

		void setName(const std::string& givenName) {
			name = givenName;
		}
		std::string getName() const {
			return name;
		}
		std::string getCurrentState() const {
			return currentState.name;
		}

		//Parameters
		void addParameters(parameterControllerType newParam) {
			parameters.push_back(newParam);
		}
		void editParameters(parameterControllerType& param);

		void deleteParameters(parameterControllerType& param);

		//States
		void addState(stateControllerType newState) {
			states.push_back(newState);
		}
		void editState(stateControllerType& state);
		void deleteState(stateControllerType& state);

		//Transitions
		void addTransition(transitionControllerType newTransition, stateControllerType& state ) {
			state.transitions.push_back(newTransition);
		}
		void editTransition(transitionControllerType& transition, stateControllerType& state);
		void deleteTransition(transitionControllerType& transition, stateControllerType& state);

		//Conditions
		void addCondition(conditionsControllerType newCondition, transitionControllerType& transition) {
			transition.conditions.push_back(newCondition);
		}
		void editCondition(conditionsControllerType& condition, transitionControllerType& transition);
		void deleteCondition(conditionsControllerType& condition, transitionControllerType& transition);

		//void changeEntryState(const std::string& state) {
		//	currState = state;
		//}



		void serializeController(rapidjson::Value&);


	private:
		std::string &name;
		std::vector<parameterControllerType> parameters;
		std::vector<stateControllerType> states;
		std::string entryState;
		stateControllerType currentState;
		float elapsedTime;
		bool isReverseLooped;
	};

}