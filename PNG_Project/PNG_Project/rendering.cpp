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

#include "Debug.h"

#include "InputHandler.h"

#include <array>         // For std::array

namespace png {
	renderingSystemType::renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManager) : engineSystemType{ factoryRf, assetsManager } {
		//set the signature
		//setSignature(componentIDType::kTexture);
		setSignature(componentIDType::kColor);
		setSignature(componentIDType::kXForm);
		setSignature(componentIDType::kPosition);
	}


	void renderingSystemType::init() {
		//Initialize the rendering system
		glClearColor(0.0, 0.0, 0.0, 0.0);
		GLint w = GLHelper::width, h = GLHelper::height;
		glViewport(0, 0, w, h);
		createDebuggingLinesMesh();
		setupShader();
		glCreateBuffers(1, &translationBuffer);
		glNamedBufferStorage(translationBuffer, translationBufferSize, nullptr, GL_DYNAMIC_STORAGE_BIT);
		GLenum err;
		while ((err = glGetError()) != GL_NO_ERROR) {
			//std::cerr << "OpenGL error: " << err << std::endl;
			pngDebug::output("OpenGL error when rendering");
		}
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, translationBuffer);


		createSquareMesh();
		setupShader();

		glCreateBuffers(1, &translationBuffer);
		glNamedBufferStorage(translationBuffer, translationBufferSize, nullptr, GL_DYNAMIC_STORAGE_BIT);

		while ((err = glGetError()) != GL_NO_ERROR) {
			//std::cerr << "OpenGL error: " << err << std::endl;
			pngDebug::output("OpenGL error when rendering");
		}
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, translationBuffer);


	}

	void renderingSystemType::update() {
		//Update the rendering system
		entityType selectedEntity = engineType::selectedEntity;
		double dt = FPSControlType::getInstance().getElapsedTime();


		std::vector<xformObj> xFormDataArr{};

		// Input handler for selected entity
		int key, action;
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_UP)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x += 0.1f * static_cast<float>(dt);
				xformData.scale.y += 0.1f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}
		//Scale selectedEntity smaller
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_DOWN)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x -= 0.1f * static_cast<float>(dt);
				xformData.scale.y -= 0.1f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}

		//Rotate selectedEntity clockwise
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_LEFT)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation += M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}
		//Rotate selectedEntity counter-clockwise
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_RIGHT)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation -= M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}






		//System get the signature and operate with the data
		entityCount = 0;
		for (std::size_t i{}; i < componentFactory.getMaxEntity(); ++i) {
			if ((getSignature() & componentFactory.getSignature(i)) == getSignature()) {
				entityCount++;
				xformObj objData;
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(i);
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(i);
				objData.positionScale = glm::vec4(posData.pos.x, posData.pos.y, xformData.scale.x, xformData.scale.y);
				objData.rotation = xformData.rotation;
				/*std::cout<< "For: " << i << " Position: " << posData.pos.x << ", " << posData.pos.y 
					<< " Scale: " << xformData.scale.x << ", " << xformData.scale.y 
					<< " Rotation: " << xformData.rotation << std::endl;*/
				std::string positionData = "For " + std::to_string(i) + " Position: " + std::to_string(posData.pos.x);
				positionData += ", " + std::to_string(posData.pos.y);
				positionData += " Scale: " + std::to_string(xformData.scale.x) + ", " + std::to_string(xformData.scale.y);
				positionData += " Rotation: " + std::to_string(xformData.rotation);
				pngDebug::output(positionData, true);
				xFormDataArr.push_back(objData);
			
			}
			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}
		if (entityCount > 0) {
			glNamedBufferSubData(translationBuffer, 0, xFormDataArr.size() * sizeof(xformObj), xFormDataArr.data());
			render();
		}


	}

	void renderingSystemType::terminate() {
		//Terminate the rendering system
				// Clean up shader.
		{
			glUseProgram(0);
			glDeleteProgram(colShader.id);
			glDeleteShader(colShader.vertId);
			glDeleteShader(colShader.fragId);

			//// Detach and delete shaders after linking
			//glDetachShader(colShader.id, colShader.vertId);
			//glDetachShader(colShader.id, colShader.fragId);
			//glDeleteShader(colShader.vertId);
			//glDeleteShader(colShader.fragId);
		}

		glBindVertexArray(0);

		// Clean up box mesh.
		{
			glDeleteVertexArrays(1, &squareMesh.vao);
			glInvalidateBufferData(squareMesh.vbo);
			glInvalidateBufferData(squareMesh.ebo);
			glDeleteBuffers(1, &squareMesh.vbo);
			glDeleteBuffers(1, &squareMesh.ebo);
		}
	}

	void renderingSystemType::render() {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//Render the rendering system
		glUseProgram(colShader.id);  // Activate the shader program before rendering
		// Update the maxInstance uniform every frame
		GLint maxInstanceLocation = glGetUniformLocation(colShader.id, "maxInstance");
		glUniform1i(maxInstanceLocation, entityCount*2);
		GLenum err;
		while ((err = glGetError()) != GL_NO_ERROR) {
			//std::cerr << "OpenGL error: " << err << std::endl;
			pngDebug::output("OpenGL error when rendering");

		}

		//Draw debug lines
		glBindVertexArray(debugSquareMesh.vao);

		//componentFactory.
		if (entityCount > 1) {
			glDrawElementsInstanced(GL_LINE_LOOP, static_cast<GLsizei>(debugSquareMesh.idxCount), GL_UNSIGNED_SHORT, NULL, entityCount);
			GLenum err;
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}
		}
		else {
			glDrawElements(GL_LINE_LOOP, debugSquareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
			GLenum err;
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}

		}
		//Draw squareMesh
		glBindVertexArray(squareMesh.vao);
		//componentFactory.
		if (entityCount > 1) {
			glDrawElementsInstanced(GL_TRIANGLES, static_cast<GLsizei>(squareMesh.idxCount), GL_UNSIGNED_SHORT, NULL, entityCount);
			GLenum err;
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}
		}
		else {
			glDrawElements(GL_TRIANGLES, squareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
			GLenum err;
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}

		}
		glUseProgram(0);
		glBindVertexArray(0);
	}


	
    void renderingSystemType::createSquareMesh() {
        // Define vertex position and color attributes
        std::array<glm::vec2, 4>pos{
            glm::vec2(0.5f, -0.5f), glm::vec2(0.5f, 0.5f),
            glm::vec2(-0.5f, 0.5f), glm::vec2(-0.5f, -0.5f)
        };

        std::array<glm::vec3, 4> clr = {
            glm::vec3(1.f, 0.f, 0.f), glm::vec3(0.f, 1.f, 0.f),
            glm::vec3(0.f, 0.f, 1.f), glm::vec3(1.f, 1.f, 1.f)
        };

        constexpr unsigned short idx[6]{ 0, 1, 2, 2, 3, 0 };

        squareMesh.idxCount = 6;

        glCreateBuffers(1, &squareMesh.vbo);
        glNamedBufferStorage(squareMesh.vbo, (sizeof(glm::vec2) * pos.size()) + (sizeof(glm::vec3) * clr.size()), nullptr, GL_DYNAMIC_STORAGE_BIT);


        glNamedBufferSubData(squareMesh.vbo, 0, pos.size() * sizeof(glm::vec2), pos.data());
		glNamedBufferSubData(squareMesh.vbo, 4 * sizeof(glm::vec2), sizeof(glm::vec3) * clr.size(),clr.data());


		// encapsulate information about contents of VBO and VBO handle
		// to another object called VAO
		glCreateVertexArrays(1, &squareMesh.vao);

		// for vertex position array, we use vertex attribute index 8
		// and vertex buffer binding point 3
		glEnableVertexArrayAttrib(squareMesh.vao, 8);
		glVertexArrayVertexBuffer(squareMesh.vao, 3, squareMesh.vbo, 0, sizeof(glm::vec2));

		glVertexArrayAttribFormat(squareMesh.vao, 8, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(squareMesh.vao, 8, 3);
		// for vertex color array, we use vertex attribute index 9
		// and vertex buffer binding point 4
		glEnableVertexArrayAttrib(squareMesh.vao, 9);
		glVertexArrayVertexBuffer(squareMesh.vao, 4, squareMesh.vbo, sizeof(glm::vec2) * pos.size(), sizeof(glm::vec3));
		glVertexArrayAttribFormat(squareMesh.vao, 9, 3, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(squareMesh.vao, 9, 4);

        glCreateBuffers(1, &squareMesh.ebo);
        glNamedBufferStorage(squareMesh.ebo, 6 * sizeof(unsigned short), idx, GL_DYNAMIC_STORAGE_BIT);

		glVertexArrayElementBuffer(squareMesh.vao, squareMesh.ebo);
		glBindVertexArray(0);

       /* glCreateVertexArrays(1, &squareMesh.vao);
        glEnableVertexArrayAttrib(squareMesh.vao, 0);
        glVertexArrayVertexBuffer(squareMesh.vao, 0, squareMesh.vbo, 0, sizeof(glm::vec2));
        glVertexArrayAttribFormat(squareMesh.vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
        glVertexArrayAttribBinding(squareMesh.vao, 0, 0);

        glEnableVertexArrayAttrib(squareMesh.vao, 1);
        glVertexArrayVertexBuffer(squareMesh.vao, 1, squareMesh.vbo, 4 * sizeof(glm::vec2), sizeof(glm::vec2));
        glVertexArrayAttribFormat(squareMesh.vao, 1, 2, GL_FLOAT, GL_FALSE, 0);
        glVertexArrayAttribBinding(squareMesh.vao, 1, 1);

        glVertexArrayElementBuffer(squareMesh.vao, squareMesh.ebo);*/

        //assetsManagerType::getInstance().setAsset<meshType>("squareMesh", squareMesh);
    }
	void renderingSystemType::createDebuggingLinesMesh() {
		// Define vertex position and color attributes

		std::array<glm::vec2, 4>debugOuterPos{
			glm::vec2(0.51f, -0.51f), glm::vec2(0.51f, 0.51f),
			glm::vec2(-0.51f, 0.51f), glm::vec2(-0.51f, -0.51f)
		};

		std::array<glm::vec3, 4> debugClr = {
			glm::vec3(1.f, 0.f, 0.f), glm::vec3(1.f, 0.f, 0.f),
			glm::vec3(1.f, 0.f, 0.f), glm::vec3(1.f, 0.f, 0.f)
		};
		constexpr unsigned short idx[6]{ 0, 1, 2, 2, 3, 0 };

		debugSquareMesh.idxCount = 6;

		/*glCreateBuffers(1, &debugSquareMesh.vbo);
		glNamedBufferStorage(debugSquareMesh.vbo, (sizeof(glm::vec2) * debugInnerPos.size()) + (sizeof(glm::vec3) * debugClr.size()), nullptr, GL_DYNAMIC_STORAGE_BIT);*/

		glCreateBuffers(1, &debugSquareMesh.vbo);
		glNamedBufferStorage(debugSquareMesh.vbo, (sizeof(glm::vec2) * debugOuterPos.size()) + (sizeof(glm::vec3) * debugClr.size()), nullptr, GL_DYNAMIC_STORAGE_BIT);

		glNamedBufferSubData(debugSquareMesh.vbo, 0, debugOuterPos.size() * sizeof(glm::vec2), debugOuterPos.data());
		glNamedBufferSubData(debugSquareMesh.vbo, 4 * sizeof(glm::vec2), sizeof(glm::vec3) * debugClr.size(), debugClr.data());


		// encapsulate information about contents of VBO and VBO handle
		// to another object called VAO
		glCreateVertexArrays(1, &debugSquareMesh.vao);

		// for vertex position array, we use vertex attribute index 8
		// and vertex buffer binding point 3
		glEnableVertexArrayAttrib(debugSquareMesh.vao, 8);
		glVertexArrayVertexBuffer(debugSquareMesh.vao, 3, debugSquareMesh.vbo, 0, sizeof(glm::vec2));

		glVertexArrayAttribFormat(debugSquareMesh.vao, 8, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(debugSquareMesh.vao, 8, 3);
		// for vertex color array, we use vertex attribute index 9
		// and vertex buffer binding point 4
		glEnableVertexArrayAttrib(debugSquareMesh.vao, 9);
		glVertexArrayVertexBuffer(debugSquareMesh.vao, 4, debugSquareMesh.vbo, sizeof(glm::vec2) * debugOuterPos.size(), sizeof(glm::vec3));
		glVertexArrayAttribFormat(debugSquareMesh.vao, 9, 3, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(debugSquareMesh.vao, 9, 4);

		glCreateBuffers(1, &debugSquareMesh.ebo);
		glNamedBufferStorage(debugSquareMesh.ebo, 6 * sizeof(unsigned short), idx, GL_DYNAMIC_STORAGE_BIT);

		glVertexArrayElementBuffer(debugSquareMesh.vao, debugSquareMesh.ebo);
		glBindVertexArray(0);

	}
	void checkShaderCompilation(GLuint shader) {
		GLint success;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			char infoLog[512];
			glGetShaderInfoLog(shader, 512, nullptr, infoLog);
			//std::cerr << "ERROR: Shader Compilation Failed\n" << infoLog << std::endl;
			pngDebug::output("ERROR: Shader Compilation Failed");

		}
	}

	void checkProgramLinking(GLuint program) {
		GLint success;
		glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (!success) {
			char infoLog[512];
			glGetProgramInfoLog(program, 512, nullptr, infoLog);
			//std::cerr << "ERROR: Program Linking Failed\n" << infoLog << std::endl;
			pngDebug::output("ERROR: Program Linking Failed");

		}
	}
	void renderingSystemType::setupShader() {


		char const* vertexShader[]{ R"(
        #version 450 core
        layout (location=8) in vec2 aVertexPosition;
        layout (location=9) in vec3 aVertexColor;
		struct xformObj {
			vec4 positionScale;  // (x, y, scaleX, scaleY)
			float rotation;      // Rotation in radians
		};
		layout(std430, binding = 0) buffer TranslationBuffer {

			xformObj translations[];
		};
		

        layout (location=0) out vec3 vColor;
		uniform int maxInstance;  // Maximum number of instances to process

        void main() {
			if (gl_InstanceID >= maxInstance) {
				gl_Position = vec4(0.0);  // Set to a default position
				return;
			}
			// Apply scaling to the local vertex position
			float scale_x = translations[gl_InstanceID].positionScale.z;
			float scale_y = translations[gl_InstanceID].positionScale.w;
			vec2 scaledPosition = vec2(aVertexPosition.x * scale_x, aVertexPosition.y * scale_y);

			// Apply rotation around the origin (local center)
			float rotation = translations[gl_InstanceID].rotation;
			float c = cos(rotation);
			float s = sin(rotation);
			mat2 rot = mat2(c, -s, s, c);
			vec2 rotatedPosition = rot * scaledPosition;

			// Apply translation to move the object to its final position
			float pos_x = rotatedPosition.x + translations[gl_InstanceID].positionScale.x;
			float pos_y = rotatedPosition.y + translations[gl_InstanceID].positionScale.y;

			// Final position in clip space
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
		checkShaderCompilation(colShader.vertId);

		glShaderSource(colShader.fragId, 1, fragShader, nullptr);
		glCompileShader(colShader.fragId);
		checkShaderCompilation(colShader.fragId);

		glAttachShader(colShader.id, colShader.vertId);
		glAttachShader(colShader.id, colShader.fragId);
		glLinkProgram(colShader.id);
		checkProgramLinking(colShader.id);

		GLint maxInstanceLocation = glGetUniformLocation(colShader.id, "maxInstance");

		// Set the uniform value for maxInstance
		int maxInstance = entityCount;  // Example value for the number of instances
		glUseProgram(colShader.id);
		glUniform1i(maxInstanceLocation, maxInstance);
	}

	void renderingSystemType::cleanup() {

		return;
	}


}