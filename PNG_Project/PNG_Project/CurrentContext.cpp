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

#include "ImGui/imgui.h"

namespace png {
	void currentContextType::init() {
		//Init for level editor data
		
	}
	void currentContextType::update() {
		//Update for level editor data
		editorContext.availableSize = ImGui::GetContentRegionAvail();
		editorContext.windowPos = ImGui::GetCursorScreenPos();
		editorContext.windowSize = ImGui::GetWindowSize();
	}
}