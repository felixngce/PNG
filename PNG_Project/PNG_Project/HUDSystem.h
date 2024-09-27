#pragma once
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
		void RenderUI(volumeComponentType& volume);

	private:
		GLuint loadTexture(fileManagerType);
	};
	extern HUDSystem* hudSys;

}
