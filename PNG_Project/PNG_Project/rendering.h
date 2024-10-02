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
		renderingSystemType(factoryType& factoryRf);
		void init() override;
		void update() override;
		void terminate() override;
		void render();
		void spawn2500Entities();
		GLuint loadTexture(const std::string& filename);
		void createSquareMesh();
		void setupShader();
		void cleanup();
	private:
		//Temp???
		meshType squareMesh;
		shaderType colShader;
		shaderType texShader;
		textureType texture;
		size_t entityCount;

		GLsizeiptr translationBufferSize = 2550 * sizeof(xformObj);
		GLuint translationBuffer = 0;


	};


}