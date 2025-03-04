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
			glm::mat4 transform;
			glm::vec4 color;     // 16 bytes
		};

		renderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{ factoryRf }, assetsManager{ assetsManagerRf }
			, debugSquareMesh{}, entityCount{ 0 }, squareMesh{}, projection{}, frameBuffer{}, frameBufferTexture{} {}
		virtual void init() override;
		virtual void update() override;
		virtual void render();
		virtual void terminate() override;
		void toggleFade();
		bool getFade();

	protected:
		void drawFadeInOut();
		void createSquareMesh();
		void createDebuggingLinesMesh();
		void setupQuadGeometry();
		void setupFrameBuffer();
		void rescaleFrameBuffer(GLuint);
		void invalidate();
		void clearFrameBufferColor();
		void populateMatchingEntities();
		
		//void setupColorPickingFrameBuffer();
		//void encodeEntityIDToColor(entityType entityID, float& r, float& g, float& b);
		//entityType decodeColorToEntityID(float r, float g, float b);
		//entityType getEntityUnderMouse(int mouseX, int mouseY, int screenHeight, GLuint pickingTexture);

		void toRenderBackground(bool toRender) { renderBackground = toRender; }
		//void renderColorPicker();
		void displayFrameBuffer(GLuint frameBufferTexture);
		void spawn2500Entities();
		void cleanup();
		bool fadeIn = true;

	private:	
		//textureType texture;
		size_t entityCount;

		glm::mat4 projection;

		GLsizeiptr shaderDataBufferSize = 2550 * sizeof(xformObj);
		GLuint shaderDataBuffer = 0;

		GLuint baseQuadVAO{};
		GLuint baseQuadVBO{};

		GLuint textureArray{};
		GLint oldWidth = 0;
		GLint oldHeight = 0;

		bool renderBackground = false;
	protected:
		GLuint frameBuffer;
		GLuint frameBufferTexture;
		factoryType& componentFactory;
		assetsManagerType& assetsManager;

		meshType squareMesh;
		meshType debugSquareMesh;
	};

	class editorRenderingSystemType : public renderingSystemType {
	public:
		editorRenderingSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf):
		renderingSystemType(factoryRf, assetsManagerRf) {}
		void init() override;
		void update() override;
		//void render() override;
		void terminate() override;
	

	private:
		
		GLuint colorPickingFrameBuffer{};
		GLuint colorPickingFrameBufferTexture{};
		void renderColorPicker();
		//void createDebuggingLinesMesh();
		void setupColorPickingFrameBuffer();
		void encodeEntityIDToColor(entityType entityID, float& r, float& g, float& b);
		entityType decodeColorToEntityID(float r, float g, float b);
		entityType getEntityUnderMouse(int mouseX, int mouseY, int screenHeight, GLuint pickingTexture);
		void drawSelectedEntityOutline(entityType entityID);
		void renderLinesOnAxis();
		void createLineAxisBuffer();
		meshType lineMesh{};


	};





}  // namespace png