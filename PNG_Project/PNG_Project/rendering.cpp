/*!
@file       Rendering.cpp
@author  	f.ng@digipen.edu
@co-author	parminder.singh@digipen.edu
@date    	22/03/2024

This file implements functionality useful and necessary to build OpenGL
applications.

*/
#include "Rendering.h"

#include "Vector2D.h"

#include "InputHandler.h"

namespace png {
	//
	void renderingSystemType::init() {
		//Initialize the rendering system
		glClearColor(0.0, 0.0, 0.0, 0.0);

	}

	void renderingSystemType::update() {
		//Update the rendering system
		int key, action;
		
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_U)) {
			std::cout << "Hello\n";
		}
	}

	void renderingSystemType::terminate() {
		//Terminate the rendering system
	}

	void renderingSystemType::render() {
		//Render the rendering system
	}

	void renderingSystemType::createSquareMesh() {
		meshType squareMesh;
		Vec2 pos[4]
		{
			Vec2{ -0.5f, 0.5f },
			Vec2{ -0.5f, -0.5f },
			Vec2{ 0.5f, -0.5f },
			Vec2{ 0.5f, 0.5f }
		};
		Vec2 uv[4]
		{
			Vec2{ 0.0f, 1.0f },
			Vec2{ 0.0f, 0.0f },
			Vec2{ 1.0f, 0.0f },
			Vec2{ 1.0f, 1.0f }
		};
		constexpr unsigned short idx[6]{ 0, 1, 2, 2, 3, 0 };

		squareMesh.idxCount = 6;

		glCreateBuffers(1, &squareMesh.vbo);
		glNamedBufferStorage(squareMesh.vbo, 8 * sizeof(Vec2), nullptr, GL_DYNAMIC_STORAGE_BIT);
		glNamedBufferSubData(squareMesh.vbo, 0, 4 * sizeof(Vec2), pos);
		glNamedBufferSubData(squareMesh.vbo, 4 * sizeof(Vec2), 4 * sizeof(Vec2), uv);

		glCreateBuffers(1, &squareMesh.ebo);
		glNamedBufferStorage(squareMesh.ebo, 6 * sizeof(unsigned short), idx, 0);

		glCreateVertexArrays(1, &squareMesh.vao);
		glEnableVertexArrayAttrib(squareMesh.vao, 0);
		glVertexArrayVertexBuffer(squareMesh.vao, 0, squareMesh.vbo, 0, sizeof(Vec2));
		glVertexArrayAttribFormat(squareMesh.vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(squareMesh.vao, 0, 0);

		glEnableVertexArrayAttrib(squareMesh.vao, 1);
		glVertexArrayVertexBuffer(squareMesh.vao, 1, squareMesh.vbo, 4 * sizeof(Vec2), sizeof(Vec2));
		glVertexArrayAttribFormat(squareMesh.vao, 1, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(squareMesh.vao, 1, 1);

		glVertexArrayElementBuffer(squareMesh.vao, squareMesh.ebo);

		assetsManagerType::getInstance().setAsset<meshType>("squareMesh", squareMesh);
	}

	void renderingSystemType::setupShader() {
		shaderType colShader;

		char const* vertexShader[]{ R"(
        #version 450 core
        layout (location=8) in vec2 aVertexPosition;
        layout (location=9) in vec3 aVertexColor;

        layout(std430, binding = 0) buffer TranslationBuffer {
            vec4 translations[];
        };

        layout (location=0) out vec3 vColor;

        void main() {
	        float scale_x = translations[gl_InstanceID].z;
	        float scale_y = translations[gl_InstanceID].w;
	        float pos_x = aVertexPosition.x * scale_x + translations[gl_InstanceID].x;
	        float pos_y = aVertexPosition.y * scale_y + translations[gl_InstanceID].y;

	        gl_Position = vec4(pos_x, pos_y, 0.0, 1.0);

	        vColor = aVertexColor;
        }
    )" };

		char const* fragShader[]{ R"(
        #version 450 core

        layout (location=0) in vec3 vInterpColor;

        layout (location=0) out vec4 fFragColor;

        void main () {
	        fFragColor = vec4(vInterpColor, 1.0);
        }
    )" };

		colShader.id = glCreateProgram();
		colShader.vertId = glCreateShader(GL_VERTEX_SHADER);
		colShader.fragId = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(colShader.vertId, 1, vertexShader, nullptr);
		glCompileShader(colShader.vertId);

		glShaderSource(colShader.fragId, 1, fragShader, nullptr);
		glCompileShader(colShader.fragId);

		glAttachShader(colShader.id, colShader.vertId);

		glAttachShader(colShader.id, colShader.fragId);
		glLinkProgram(colShader.id);
	}


}