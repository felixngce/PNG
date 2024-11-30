#pragma once

/* Start Header
*****************************************************************/
/*!
\file   HUDSystem.h
\author Soo En Serene, s.enserene, 2301500
\par    s.enserene@digipen.edu
\date   Sept 21, 2024
\brief  This declares functions for HUD system.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "factory.h"
#include <string>
#include <iostream>
#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_glfw.h"
//#include "ImGui/backends/imgui_impl_opengl2.h"
#include <GLFW/glfw3.h>

namespace png
{	
	class fileManagerType;
	class HUDSystem {
	public:
		void initialize();
		void Update();
		void RenderUI(audioComponentType& audio);

	private:
		GLuint loadTexture(fileManagerType);
	};
	extern HUDSystem* hudSys;

}
