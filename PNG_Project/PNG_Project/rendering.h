#pragma once

#include "GraphicsInclude.h"
#include "Engine.h"
#include "Assets.h"
#include "System.h"

namespace png {
	class renderingSystemType : public engineSystemType {


	public:

		struct xformObj {
			glm::vec4 positionScale;
			float rotation;
			float padding[3];         // Add padding to match 16-byte alignment

		};
		renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManager);
		void init() override;
		void update() override;
		void terminate() override;
		void render();

		void createSquareMesh();
		void createDebuggingLinesMesh();
		void setupShader();
		void cleanup();
	private:
		//Temp???
		meshType squareMesh;
		meshType debugSquareMesh;
		shaderType colShader;
		textureType texture;
		size_t entityCount;

		GLsizeiptr translationBufferSize = 100 * sizeof(xformObj);
		GLuint translationBuffer = 0;


	};


}