/* Start Header
*****************************************************************/
/*!
\file CurrentContext.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu

\date Nov 16, 2024
\brief This contain the runtime data of the current context that used across different systems

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#pragma	once

#include <GLFW/glfw3.h>
#include "Vector2D.h"

namespace png {
	enum class testSceneStateType
	{
		kStop,
		kPause,
		kPlay,
	};
	
	class sceneContextType {
	public:
		void setState(testSceneStateType);
		testSceneStateType currState();
	private:
		testSceneStateType testSceneState{testSceneStateType::kStop};
	};
	
	struct windowContextType {
		Vector2DType windowSize;
	};

	

	struct levelEditorContextType {
		//Vector2DType getAvailableSize() { return { static_cast<float>(png::GLHelper::width), static_cast<float>(png::GLHelper::height) }; }
		//Vector2DType getWindowPosition() { return ImGui::GetCursorScreenPos(); }

		GLuint gameTextureID;

		bool hasBackground;
		bool hasDebug;
		bool reloadScript;
		bool reloadIndex;
	};
	
	class currentContextType {
	public:
		static currentContextType& getInstance() { static currentContextType instance; return instance; }
		void init();

		windowContextType& getWindowContext() { return windowContext; }
		levelEditorContextType& getEditorContext() { return editorContext; }
		sceneContextType& getSceneContext() { return sceneContext; }
	private:
		windowContextType windowContext;
		levelEditorContextType editorContext;
		sceneContextType sceneContext;
	private:
		currentContextType() : windowContext{}, editorContext{}, sceneContext{} {};
	};
}