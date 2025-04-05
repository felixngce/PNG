/* Start Header
*****************************************************************/
/*!
\file CurrentContext.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu

\date Nov 16, 2024
\brief This contain the implementation of the current context

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "CurrentContext.h"
#include <iostream>
#include "ImGui/imgui.h"

namespace png {
	void sceneContextType::setState(testSceneStateType newState) {
		testSceneState = newState;
	}
	testSceneStateType sceneContextType::currState() {
		return testSceneState;
	}

	void sceneContextType::setTransitionState(transitionStateType state){
		transitionState = state;
	}

	transitionStateType sceneContextType::getTransitionState()
	{
		return transitionState;
	}

	void sceneContextType::offFocusSetState(){
		stateBeforeOffFocus = currState();
		if (currState() == testSceneStateType::kPlay) {
			setState(testSceneStateType::kPause);
		}

	}

	void sceneContextType::focusSetState()
	{
#ifdef ENABLE_EDITOR
		setState(stateBeforeOffFocus);
#else
		setState(testSceneStateType::kPlay);
#endif // #ifdef ENABLE_EDITOR

		
	}

	void sceneContextType::setTransitionTime(double length){
		transitionTime = length;
	}

	double sceneContextType::getTransitionTime()
	{
		return transitionTime;
	}

	void fpsControlType::start() {
		prevTimeStart = timeStart;
		timeStart = glfwGetTime();
		return;
	}
	void fpsControlType::end() {
		timeEnd = glfwGetTime();
		return;
	}
	void fpsControlType::update() {
		noOfSteps = 0;
		deltaTime = timeEnd - prevTimeStart;
		accumulatedTime += deltaTime;
		while (accumulatedTime >= fixedDT) {
			accumulatedTime -= fixedDT;
			noOfSteps++;
		}
	}

	double fpsControlType::getCurrentFPS() {
		return 1.0 / deltaTime;
	}

	double fpsControlType::measureTime(std::function<void()> func) {
		double startTime = glfwGetTime();
		func();
		double endTime = glfwGetTime();
		return endTime - startTime;
	}
	
	void currentContextType::init() {
		//Init for level editor data
		getEditorContext().hasBackground = false;
		getEditorContext().cursorInGameDockspace = false;
	}
	
	void currentContextType::update() {
		fpsControl.update();
	}

}