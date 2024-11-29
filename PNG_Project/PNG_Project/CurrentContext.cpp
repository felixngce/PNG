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
#include "iostream"

namespace png {
	void currentContextType::init() {
		//Init for level editor data
		getEditorContext().hasBackground = false;
#ifdef ENABLE_EDITOR
		getSceneContext().setState(testSceneStateType::kStop);
		std::cout << "Editor Mode" << std::endl;
#else
		getSceneContext().setState(testSceneStateType::kPlay);
		std::cout << "Game Runtime Mode" << std::endl;
#endif
	}
	

	void sceneContextType::setState(testSceneStateType newState) {
		testSceneState = newState;
	}
	testSceneStateType sceneContextType::currState() {
		return testSceneState;
	}

}