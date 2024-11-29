#pragma once
#include "factory.h"
#include <string>
#include <iostream>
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
