#pragma once

#include "GraphicsInclude.h"
#include "Engine.h"
#include "Assets.h"

namespace png {
	/// <summary>
	/// /
	/// </summary>
	class renderingSystemType : engineSystemType {
		void init() override;
		void update() override;
		void render();

		void createSquareMesh();
		void setupShader();
	};
}