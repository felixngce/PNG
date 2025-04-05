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

#include <functional>

#include "ImGui/imgui.h"
#include <GLFW/glfw3.h>

namespace png {
	enum class testSceneStateType
	{
		kStop,
		kPause,
		kPlay,
	};

	enum class transitionStateType {
		kNone,
		kOnExit,
		kOnEnter,
	};
	
	class sceneContextType {
	public:
		void setState(testSceneStateType);
		testSceneStateType currState();

		void setTransitionState(transitionStateType state);
		transitionStateType getTransitionState();

		void offFocusSetState();
		void focusSetState();

		void setTransitionTime(double length);
		double getTransitionTime();
	public:
		double accumulatedTransTime{};
	private:
		testSceneStateType testSceneState{testSceneStateType::kStop};

		transitionStateType transitionState{ transitionStateType::kNone };
		double transitionTime{};
		
		testSceneStateType stateBeforeOffFocus;
	};
	
	class windowContextType {
	public:
		void quit() { toExit = true; }
		bool isQuiting() { return toExit; }
	public:
		ImVec2 windowSize;
	private:
		bool toExit = false;
	};

	class fpsControlType {
	public:
		void start();
		void end();
		void update();
		double getCurrentFPS();
		
		/*
		\brief
			Used to measure time between update funtion
		*/
		double measureTime(std::function<void()> func);
	public:
		//User defined frame rate
		const double fixedDT{ 1.0 / 100.0 };
		int noOfSteps{};
	private:
		double accumulatedTime{ 0.0 };
		double deltaTime{};
		double timeStart{};
		double prevTimeStart{};
		double timeEnd{};
	};

	struct levelEditorContextType {
		ImVec2 getAvailableSize() { return ImGui::GetContentRegionAvail(); }
		ImVec2 getWindowPosition() { return ImGui::GetCursorScreenPos(); }

		GLuint gameTextureID;

		bool hasBackground;
		bool hasDebug;
		bool reloadScript;
		bool reloadIndex;
		bool cursorInGameDockspace;
	};
	
	class currentContextType {
	public:
		static currentContextType& getInstance() { static currentContextType instance; return instance; }
		void init();
		void update();

		windowContextType& getWindowContext() { return windowContext; }
		levelEditorContextType& getEditorContext() { return editorContext; }
		sceneContextType& getSceneContext() { return sceneContext; }
		fpsControlType& getFPSControl() {
			return fpsControl; }
	private:
		windowContextType windowContext;
		levelEditorContextType editorContext;
		sceneContextType sceneContext;
		fpsControlType fpsControl;
	private:
		currentContextType() : windowContext{}, editorContext{}, sceneContext{} {};
	};
}