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
			float r, g, b;        // Add padding to match 16-byte alignment


		};
		renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManager);
		void init() override;
		void update() override;
		void terminate() override;
		void render();
		void spawn2500Entities();
		void toRenderBackground(bool toRender) { renderBackground = toRender; }
		GLuint loadTexture(const std::string& filename);
		void createSquareMesh();
		void createDebuggingLinesMesh();
		void setupShader();
		void cleanup();
	private:
		//Temp???
		meshType squareMesh;
		meshType debugSquareMesh;
		shaderType colShader;
		shaderType texShader;
		textureType texture;
		size_t entityCount;

		glm::mat4 projection;

		GLsizeiptr shaderDataBufferSize = 2550 * sizeof(xformObj);
		GLuint shaderDataBuffer = 0;

		bool renderBackground = false;


	};


}