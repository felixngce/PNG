#pragma once

#include "GraphicsInclude.h"
#include "Engine.h"
#include "Assets.h"

namespace png {
	/// <summary>
	/// /
	/// </summary>
	class renderingSystemType : public engineSystemType {
	public:
		renderingSystemType(factoryType& factoryRf) : engineSystemType(factoryRf) {}
		void init() override;
		void update() override;
		void terminate() override;
		void render();

		void createSquareMesh();
		void setupShader();
		void cleanup();
	private:

		meshType squareMesh;
		shaderType colShader;
		textureType texture;

	};


}