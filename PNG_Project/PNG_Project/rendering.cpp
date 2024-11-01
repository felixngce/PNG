/*!************************************************************************
\file   Rendering.cpp
\author Felix Ng Chin Ee, 2301432, f.ng@digipen.edu

\date 29 Sep 2024

\brief
	This file implements the rendering system for the game engine. It includes
	the initialization, update, rendering, and termination of the rendering process.
	The `renderingSystemType` class is responsible for handling shaders, textures,
	buffer objects, and entity management. It also handles rendering of instances,
	including position, rotation, and scale of entities based on their respective components.

\The functions consist of:
	- init(): Initializes the rendering system, sets up the shaders, VAOs, textures, and buffer objects.
	- update(): Updates entity transformations, handles user input, and prepares data for rendering.
	- render(): Executes the rendering process, drawing the background, entities, and debugging lines if enabled.
	- terminate(): Cleans up the resources such as shaders, buffers, and textures when the system shuts down.
	- spawn2500Entities(): Dynamically spawns or removes 2500 entities with randomized positions, scales, colors, and rotations.
	- loadTexture(): Loads a texture from a given file path, configures texture parameters, and generates mipmaps.
	- createSquareMesh(): Sets up the vertex and element buffers for a square mesh, used in rendering instances.
	- createDebuggingLinesMesh(): Creates the mesh for debugging lines, used to visualize boundaries.
	- checkShaderCompilation(): Checks and logs errors during the compilation of shaders.
	- checkProgramLinking(): Checks and logs errors during the linking of shader programs.
	- printBufferRawData(): Prints the raw buffer data as bits for debugging purposes.
************************************************************************/
#include <array>         // For std::array

#include "Rendering.h"
#include "Engine.h"
#include "Vector2D.h"
#include "System.h"
#include "Debug.h"
#include "Maths.h"
#include "InputHandler.h"
#include "Assets.h"


#define STB_IMAGE_IMPLEMENTATION  // Required for stb_image.h
#include "stb_image.h"

#include "ext/matrix_transform.hpp"
#include "gtc/matrix_transform.hpp"
#include "gtc/type_ptr.hpp"
namespace png {

	//Attach CHECK_GL_ERROR(func) to any OpenGL function to debug
	void checkOpenGLError(const char* stmt, const char* fname, int line) {
		GLenum err = glGetError();
		if (err != GL_NO_ERROR) {
			std::string out = "OpenGL error ";
			out += err + " at ";
			pngDebug::output(out, true);
			pngDebug::output(fname);
			std::string out2 = ":" + line;
			out2 += " - for ";
			pngDebug::output(out2, true);
			pngDebug::output(stmt);
		}
	}

	#define CHECK_GL_ERROR(stmt) do { \
			stmt; \
			checkOpenGLError(#stmt, __FILE__, __LINE__); \
	} while (0)



	//GLuint renderingSystemType::loadTexture(const std::string& filename) {
	//	GLuint textureID;
	//	glGenTextures(1, &textureID);
	//	glBindTexture(GL_TEXTURE_2D, textureID);

	//	int width, height, nrChannels;
	//	stbi_set_flip_vertically_on_load(true);  // Flip the image vertically
	//	
	//	unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrChannels, 0);
	//	if (data) {
	//		GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;
	//		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
	//		glGenerateMipmap(GL_TEXTURE_2D);

	//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//	}
	//	else {
	//		//std::cerr << "Failed to load texture: " << filename << std::endl;
	//		pngDebug::output("Failed to load texture");
	//		pngDebug::output(filename, true);
	//		glDeleteTextures(1, &textureID);
	//		textureID = 0;
	//	}

	//	stbi_image_free(data);  // Free the loaded image
	//	return textureID;
	//}

	void renderingSystemType::init() {
		//The system will only interact with entities that have at least the following components
		setSignature(componentIDType::kColor);
		setSignature(componentIDType::kPosition);
		setSignature(componentIDType::kXForm);
		//setSignature(componentIDType::kTexture);

		//Initialize the rendering system
		glClearColor(0.0, 0.0, 0.0, 0.0);

		setupFrameBuffer();
		createDebuggingLinesMesh();
		setupShader();

		// I assume this is for the instancing buffer?
		glCreateBuffers(1, &shaderDataBuffer);
		glNamedBufferStorage(shaderDataBuffer, shaderDataBufferSize, nullptr, GL_DYNAMIC_STORAGE_BIT);


		GLenum err;
		while ((err = glGetError()) != GL_NO_ERROR) {
			pngDebug::output("OpenGL error when rendering");
		}
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, shaderDataBuffer);


		createSquareMesh();
		setupQuadGeometry();

		
		GLint w = GLHelper::width, h = GLHelper::height;
		float aspectRatio = static_cast<float>(w) / static_cast<float>(h);
		projection = glm::ortho(-aspectRatio, aspectRatio, -1.0f, 1.0f, -1.0f, 1.0f); // Passed into shader

	}

	/*
	* Base quad geometry that most (if not all) sprites will use.
	* 
	*/
	void renderingSystemType::setupQuadGeometry() {

		float quadVertices[] = {
			// positions   // texCoords
			-1.0f,  1.0f,  0.0f, 1.0f,   // top-left
			-1.0f, -1.0f,  0.0f, 0.0f,   // bottom-left
			 1.0f, -1.0f,  1.0f, 0.0f,   // bottom-right
			 1.0f,  1.0f,  1.0f, 1.0f    // top-right
		};

		unsigned int quadIndices[] = {
			0, 1, 2,
			2, 3, 0
		};

		GLuint EBO;
		glGenVertexArrays(1, &baseQuadVAO);
		glGenBuffers(1, &baseQuadVBO);
		glGenBuffers(1, &EBO);
		// bind VAO
		glBindVertexArray(baseQuadVAO);

		//bind VBO
		glBindBuffer(GL_ARRAY_BUFFER, baseQuadVBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

		//bind EBO
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

		// Set the vertex attribute pointers
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glBindVertexArray(0);
	}

	//Main frame buffer that all game-related rendering will target
	void renderingSystemType::setupFrameBuffer() {

		glGenFramebuffers(1, &frameBuffer);

		// Makes any opengl calls automatically redirect to the frame buffer
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);

		// Create a texture to attach to the framebuffer
		glGenTextures(1, &frameBufferTexture);
		glBindTexture(GL_TEXTURE_2D, frameBufferTexture);

		GLint w = GLHelper::width, h = GLHelper::height;
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// Attach the texture to the framebuffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, frameBufferTexture, 0);

		// Passes the texture ID to the engine for imgui display
		engineType::setTextureID(frameBufferTexture);

		// Check for completeness
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			pngDebug::output("OpenGL frame buffer failed");
		}
		glBindFramebuffer(GL_FRAMEBUFFER, 0); // Unbind
	}

	void renderingSystemType::update() {

		// Necessary to switch context from main window to frame buffer
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);



		/*entityType selectedEntity = engineType::getSelectedEntity();*/
		//double dt = FPSControlType::getInstance().getElapsedTime();



		////Scale selectedEntity larger
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_UP)) {
		//	//InputHandler::getInstance().key
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
		//		xformData.scale.x += 2.f * static_cast<float>(dt);
		//		xformData.scale.y += 2.f * static_cast<float>(dt);
		//		componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
		//	}
		//}
		////Scale selectedEntity smaller
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_DOWN)) {
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
		//		xformData.scale.x -= 2.f * static_cast<float>(dt);
		//		xformData.scale.y -= 2.f * static_cast<float>(dt);
		//		componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
		//	}
		//}

		////Rotate selectedEntity clockwise
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_LEFT)) {
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
		//		xformData.rotation += M_PI_2D * static_cast<float>(dt);
		//		componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
		//	}
		//}
		////Rotate selectedEntity counter-clockwise
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_RIGHT)) {
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
		//		xformData.rotation -= M_PI_2D * static_cast<float>(dt);
		//		componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
		//	}
		//}
		////Scale selectedEntity larger
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_W)) {
		//	//InputHandler::getInstance().key
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
		//		//posData.pos.x += 1.f * static_cast<float>(dt);
		//		posData.pos.y += 3.f * static_cast<float>(dt);
		//		componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		//	}
		//}
		////Scale selectedEntity larger
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_S)) {
		//	//InputHandler::getInstance().key
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
		//		//posData.pos.x += 1.f * static_cast<float>(dt);
		//		posData.pos.y -= 3.f * static_cast<float>(dt);
		//		componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		//	}
		//}
		////Scale selectedEntity larger
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_A)) {
		//	//InputHandler::getInstance().key
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
		//		posData.pos.x -= 3.f * static_cast<float>(dt);
		//		//posData.pos.y += 1.f * static_cast<float>(dt);
		//		componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		//	}
		//}
		////Scale selectedEntity larger
		//if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_D)) {
		//	//InputHandler::getInstance().key
		//	if (selectedEntity < componentFactory.getEntityCount()) {
		//		positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
		//		posData.pos.x += 3.f * static_cast<float>(dt);
		//		//posData.pos.y += 1.f * static_cast<float>(dt);
		//		componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
		//	}
		//}
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_B)) {
			spawn2500Entities();
			InputHandler::getInstance(). setKeyPressed(GLFW_KEY_B, false);
		}

		std::vector<xformObj> shaderDataArr{}; // Whole data 


		//System gets each entity's data based on matching signature
		entityCount = 0;
		size_t maxEntity = componentFactory.getMaxEntity();
		for (std::size_t i{}; i < maxEntity; ++i) {
			if (!componentFactory.isPrefab(i) && (getSignature()& componentFactory.getSignature(i)) == getSignature()) {
				entityCount++;
				xformObj objData;
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(i);
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(i);
				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(i);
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
				///xFormDataArr.push_back(objData);
				//Padding to ensure the size of the struct is a multiple of 16 bytes
				objData.r = colorData.r;
				objData.g = colorData.g;
				objData.b = colorData.b;

				shaderDataArr.push_back(objData);
			
			}
			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}
		if (entityCount > 0) {
			// Update the buffer data for adding / removing entities
			glNamedBufferSubData(shaderDataBuffer, 0, shaderDataArr.size() * sizeof(xformObj), shaderDataArr.data());
		}
		render();
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	
	void renderingSystemType::render() {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		//temp
		textureType& texture = assetsManager.getAsset<textureType>("Tile_Cracked_Star_Fill");

		// Render the fullscreen quad
		glBindVertexArray(baseQuadVAO);
		if (engineType::isBackgroundSet()) {
			CHECK_GL_ERROR(glUseProgram(texShader.id));
			// Bind the background texture
			glActiveTexture(GL_TEXTURE0);
			CHECK_GL_ERROR(glBindTexture(GL_TEXTURE_2D, texture.id));
			glUniform1i(glGetUniformLocation(texShader.id, "backgroundTexture"), 0);
			CHECK_GL_ERROR(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
		}
		GLenum err;		
		while ((err = glGetError()) != GL_NO_ERROR) {
			//std::cerr << "OpenGL error: " << err << std::endl;
			pngDebug::output("OpenGL error when rendering");

		}
		glUseProgram(colShader.id);  // Activate the shader program before rendering
		// Update the maxInstance uniform every frame
		GLint maxInstanceLocation = glGetUniformLocation(colShader.id, "maxInstance");
		GLint projLocation = glGetUniformLocation(colShader.id, "projection");

		glUniform1i(maxInstanceLocation, static_cast<GLint>(entityCount));
		glUniformMatrix4fv(projLocation, 1, GL_FALSE, glm::value_ptr(projection));
		while ((err = glGetError()) != GL_NO_ERROR) {
			//std::cerr << "OpenGL error: " << err << std::endl;
			pngDebug::output("OpenGL error when rendering");

		}
		if (engineType::isDebug()) {
			//Draw debug lines
			glBindVertexArray(debugSquareMesh.vao);
			//componentFactory.
			if (entityCount > 1) {
				glDrawElementsInstanced(GL_LINE_LOOP, static_cast<GLsizei>(debugSquareMesh.idxCount), GL_UNSIGNED_SHORT, NULL, static_cast<GLsizei>(entityCount));
				while ((err = glGetError()) != GL_NO_ERROR) {
					//std::cerr << "OpenGL error: " << err << std::endl;
					pngDebug::output("OpenGL error when rendering");

				}
			}
			else {
				glDrawElements(GL_LINE_LOOP, debugSquareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
				while ((err = glGetError()) != GL_NO_ERROR) {
					//std::cerr << "OpenGL error: " << err << std::endl;
					pngDebug::output("OpenGL error when rendering");

				}

			}
		}
		//Draw squareMesh
		glBindVertexArray(squareMesh.vao);
		//componentFactory.
		if (entityCount > 1) {
			glDrawElementsInstanced(GL_TRIANGLES, static_cast<GLsizei>(squareMesh.idxCount), GL_UNSIGNED_SHORT, NULL, static_cast<GLint>(entityCount));
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}
		}
		else {
			glDrawElements(GL_TRIANGLES, squareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}

		}

		engineType::setTextureID(frameBufferTexture);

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

		//Shader program setup for colored square
		char const* vertexShader[]{ R"(
        #version 450 core
        layout (location=8) in vec2 aVertexPosition;
        layout (location=9) in vec3 aVertexColor;
		struct xformObj {
			vec4 positionScale;  // (x, y, scaleX, scaleY)
			float rotation;      // Rotation in radians
			//vec3 color;          
			float r, g, b;       
		};
		layout(std430, binding = 0) buffer TranslationBuffer {

			xformObj translations[];
		};
		

        layout (location=0) out vec3 vColor;
		uniform int maxInstance;  // Maximum number of instances to process
		uniform mat4 projection;  // Projection matrix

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
			gl_Position = projection * vec4(pos_x, pos_y, 0.0, 1.0);

			// Set color from the instance data
			float r = translations[gl_InstanceID].r;
			float g = translations[gl_InstanceID].g;
			float b = translations[gl_InstanceID].b;
			vColor = vec3(r, g, b);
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

		// Buffer size for colored square is set to 2550 instances
		// maxInstance is a uniform var to tell the shader how many instances to process
		GLint maxInstanceLocation = glGetUniformLocation(colShader.id, "maxInstance");
		// Set the uniform value for maxInstance
		size_t maxInstance = entityCount; 
		glUseProgram(colShader.id);
		glUniform1i(maxInstanceLocation, static_cast<GLint>(maxInstance));



		// Shader program
		const char* vertexShaderSource[]{ R"(
		#version 450 core
		layout(location = 0) in vec2 aPos;
		layout(location = 1) in vec2 aTexCoord;
		out vec2 TexCoord;
		void main()
		{
			gl_Position = vec4(aPos, 0.0, 1.0);
			TexCoord = aTexCoord;
		}
		)" };

		const char* fragmentShaderSource[]{ R"(
		#version 450 core
		out vec4 FragColor;
		in vec2 TexCoord;
		uniform sampler2D backgroundTexture;
		void main()
		{
			FragColor = texture(backgroundTexture, TexCoord);
		}
	)" };

		texShader.id = glCreateProgram();
		texShader.vertId = glCreateShader(GL_VERTEX_SHADER);
		texShader.fragId = glCreateShader(GL_FRAGMENT_SHADER);


		glShaderSource(texShader.vertId, 1, vertexShaderSource, nullptr);
		glCompileShader(texShader.vertId);
		checkShaderCompilation(texShader.vertId);

		glShaderSource(texShader.fragId, 1, fragmentShaderSource, nullptr);
		glCompileShader(texShader.fragId);
		checkShaderCompilation(texShader.fragId);

		glAttachShader(texShader.id, texShader.vertId);
		glAttachShader(texShader.id, texShader.fragId);
		glLinkProgram(texShader.id);
		checkProgramLinking(texShader.id);
	}


	void renderingSystemType::spawn2500Entities() {
		static bool entitiesSpawned = false;
		if (!entitiesSpawned) {
			for (int i = 0; i < 2500; i++) {
				entityType sqrEntityId{};
				sqrEntityId = componentFactory.addEntity();

				//Randomly generate pos for square	
				// 

				float posX = getRandomFloat(-1.5f, 1.5f);
				float posY = getRandomFloat(-1.f, 1.f);

				float r = getRandomFloat(0.0f, 1.0f);
				float g = getRandomFloat(0.0f, 1.0f);
				float b = getRandomFloat(0.0f, 1.0f);
				Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
				positionComponentType pos{ posVec };
				componentFactory.setComponent<positionComponentType>(sqrEntityId, pos);
				//Color component
				colorComponentType color{ r, g, b, 1.0f };
				componentFactory.setComponent<colorComponentType>(sqrEntityId, color);

				//velocityComponentType velocity{ Vec2{0.0f, 0.0f} };
				//setComponent<velocityComponentType>(sqrEntityId, velocity);

				//xform component
				float scalex = getRandomFloat(0.1f, 0.5f);
				float scaley = getRandomFloat(0.1f, 0.5f);
				float rotation = getRandomFloat(0.0f, 2 * M_PI_2D);
				Vector2DType scaleVec{ scalex, scaley };
				//float rotation = 0.0f;
				xformComponentType xform{ scaleVec,rotation };
				componentFactory.setComponent<xformComponentType>(sqrEntityId, xform);
			}
			entitiesSpawned = true;
		}
		else {
			size_t maxEntity = componentFactory.getMaxEntity();
			for (int i = 0; i < maxEntity; i++) {
				if ((getSignature() & componentFactory.getSignature(i)) == getSignature()) {
					componentFactory.removeEntity(i);
					engineType::setSelectedEntity(SIZE_MAX);
				}
			}
			entitiesSpawned = false;
		}
	}

	void renderingSystemType::terminate() {
		//Terminate the rendering system
				// Clean up shader.

		//temp
		textureType& texture = assetsManager.getAsset<textureType>("Tile_Cracked_Star_Fill");

		{
			glUseProgram(0);
			glDeleteProgram(colShader.id);
			glDeleteShader(colShader.vertId);
			glDeleteShader(colShader.fragId);

			// Detach and delete shaders after linking
			
			//glDetachShader(texture.id, texShader.vertId);
			//glDetachShader(texture.id, texShader.fragId);
			//glDeleteShader(texShader.vertId);
			//glDeleteShader(texShader.fragId);

			// Detach and delete frame buffer
			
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
	void renderingSystemType::cleanup() {

		return;
	}

	void printBufferRawData(GLuint bufferID, std::size_t size) {
		// Allocate memory to hold the buffer data
		unsigned char* data = new unsigned char[size];


		// Copy buffer data to client memory
		glGetNamedBufferSubData(bufferID, 0, size, data);

		// Print out the bytes in 1s and 0s
		for (std::size_t i = 0; i < size; ++i) {
			// Print each byte as a series of 8 bits
			for (int j = 7; j >= 0; --j) {
				std::cout << ((data[i] >> j) & 1);

				pngDebug::output("%d", ((data[i] >> j)) & 1, 255, 0, 255);
			}
			std::cout << " ";  // Separate bytes for readability
			pngDebug::output(" ", 255, 0, 255);

		}
		std::cout << std::endl;
		pngDebug::output("\n", 255, 0, 255);
		delete[] data;
	}

}