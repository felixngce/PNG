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
		};
		renderingSystemType(factoryType& factoryRf);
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
		size_t entityCount;

		GLsizeiptr translationBufferSize = 100 * sizeof(xformObj);
		GLuint translationBuffer = 0;


	};


}