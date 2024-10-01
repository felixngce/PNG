#pragma once

#include "GraphicsInclude.h"
#include "Engine.h"
#include "Assets.h"

namespace png {
	class renderingSystemType : public engineSystemType {
	public:
		renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManager);
		void init() override;
		void update() override;
		void terminate() override;
		void render();

		void createSquareMesh();
		void setupShader();
		void cleanup();
	private:
		//Temp???
		meshType squareMesh;
		shaderType colShader;
		textureType texture;

	};


}