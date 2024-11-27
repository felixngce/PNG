/*!************************************************************************
\file   Rendering.h
\author Felix Ng Chin Ee, 2301432, f.ng@digipen.edu
\co-authoer Gabriel Peh, 2301454, peh.j@digipen.edu

\date 29 Sep 2024

\brief
	This file declares the rendering system for the game engine. It includes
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
#pragma once

#include "GraphicsInclude.h"
#include "Font.h"
#include "Factory.h"
#include "Assets.h"
#include "System.h"
#include "RenderBatch.h"

namespace png {
	class renderingSystemType : public baseSystemType {


	public:

		struct xformObj {
			//glm::vec4 positionScale;
			glm::mat4 transform;
			//float rotation;
			glm::vec4 color;     // 16 bytes
			//float r, g, b;        // Add padding to match 16-byte alignment
			//int padding; // To align struct to 16-byte boundaries (optional depending on padding)
			//GLuint textureID;


		};

		renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{ factoryRf }, assetsManager{ assetsManagerRf }
			, colShader{}, debugSquareMesh{}, entityCount{ 0 }, squareMesh{}, texShader{}, projection{}, frameBuffer{}, frameBufferTexture{} {}
		virtual void init() override;
		virtual void update() override;
		virtual void render();
		virtual void terminate() override;

	protected:
		void RenderText(const std::string& text, float x, float y, float scale, glm::vec3 color, size_t index);
		void createSquareMesh();
		void createDebuggingLinesMesh();
		void setupQuadGeometry();
		void setupFrameBuffer();

		void setupColorPickingFrameBuffer();
		void encodeEntityIDToColor(entityType entityID, float& r, float& g, float& b);
		entityType decodeColorToEntityID(float r, float g, float b);
		entityType getEntityUnderMouse(int mouseX, int mouseY, int screenHeight, GLuint pickingTexture);

		void toRenderBackground(bool toRender) { renderBackground = toRender; }
		void renderColorPicker();
		void displayFrameBuffer(GLuint frameBufferTexture);
		void spawn2500Entities();

		void cleanup();
	private:


		GLuint colorPickingFrameBuffer;
		GLuint colorPickingFrameBufferTexture;

		meshType squareMesh;
		meshType debugSquareMesh;
		shaderType colShader;
		shaderType texShader;
		//textureType texture;
		size_t entityCount;

		glm::mat4 projection;

		GLsizeiptr shaderDataBufferSize = 2550 * sizeof(xformObj);
		GLuint shaderDataBuffer = 0;

		GLuint baseQuadVAO{};
		GLuint baseQuadVBO{};

		GLuint textureArray{};

		bool renderBackground = false;
	protected:
		GLuint frameBuffer;
		GLuint frameBufferTexture;
		factoryType& componentFactory;
		assetsManagerType& assetsManager;
	};

	class editorRenderingSystemType : public renderingSystemType {
	public:
		editorRenderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf):
		renderingSystemType(factoryRf, assetsManagerRf) {}
		void init() override;
		void update() override;
		void render() override;
		void terminate() override;
	private:
		void renderColorPicker();
		void createDebuggingLinesMesh();
		void setupColorPickingFrameBuffer();
		void encodeEntityIDToColor(entityType entityID, float& r, float& g, float& b);
		entityType decodeColorToEntityID(float r, float g, float b);
		entityType getEntityUnderMouse(int mouseX, int mouseY, int screenHeight, GLuint pickingTexture);


	};



}  // namespace png