/*!************************************************************************
\file   Rendering.cpp
\author Felix Ng Chin Ee, 2301432, f.ng@digipen.edu
\co-author Gabriel Peh, 2301454, peh.j@digipen.edu

\date 8 Nov 2024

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
#include <cmath>

#include "Rendering.h"
#include "Engine.h"
#include "Vector2D.h"
#include "System.h"
#include "Debug.h"
#include "Maths.h"
#include "NewInputHandler.h"
#include "Assets.h"
#include "Font.h"
#include "HUDSystem.h"


#define STB_IMAGE_IMPLEMENTATION  // Required for stb_image.h
#define COUNT_TO_SWITCH_TO_INSTANCING 1000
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


	void printGLMMatrix(const glm::mat4& matrix) {
		std::cout << std::fixed << std::setprecision(4);  // Set precision for floating point
		for (int i = 0; i < 4; ++i) {
			std::cout << "| ";
			for (int j = 0; j < 4; ++j) {
				std::cout << matrix[i][j] << " ";
			}
			std::cout << "|" << std::endl;
		}
	}

	void renderingSystemType::init() {
		//The system will only interact with entities that have at least the following components
		setSignature(componentIDType::kColor);
		setSignature(componentIDType::kPosition);
		setSignature(componentIDType::kXForm);
		setSignature(componentIDType::kTexture);
		//Added
		//setSignature(componentIDType::kText);

		//Initialize the rendering system
		glClearColor(0.0, 0.0, 0.0, 0.0);

		setupFrameBuffer();
		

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

		

		shaderType InstShader = assetsManager.getAsset<shaderType>("Instancing_Sprite");

		GLint maxInstanceLocation = glGetUniformLocation(InstShader.id, "maxInstance");
		// Set the uniform value for maxInstance
		size_t maxInstance = entityCount;
		glUseProgram(InstShader.id);
		glUniform1i(maxInstanceLocation, static_cast<GLint>(maxInstance));




		//glGenTextures(1, &textureArray);
		//glBindTexture(GL_TEXTURE_2D_ARRAY, textureArray);
		//int texArrWidth = assetsManager.getAsset<textureType>("Tile_Aries_Fill").width;
		//int texArrHeight = assetsManager.getAsset<textureType>("Tile_Aries_Fill").height;
		//std::unordered_map<std::string, textureType> texMap = assetsManager.getAllAssets<textureType>();
		//int layers = texMap.size();																			//No. of textures in the texArray
		//int mipLevels = static_cast<int>(std::floor(std::log2(std::max(texArrWidth, texArrHeight))) + 1);
		//glTexStorage3D(GL_TEXTURE_2D_ARRAY, mipLevels, GL_RGBA8, texArrWidth, texArrHeight, layers);

	}

	

	static bool testRendering = false;
	std::vector<renderingSystemType::xformObj> shaderDataArr{}; // Whole data 
	std::vector<std::size_t> matchingEntities{};


	
	void renderingSystemType::update() {
		// Necessary to switch context from main window to frame buffer
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);


		if (InputHandler::spawning == true && componentFactory.getMaxEntity() < 2400) {
			spawn2500Entities();
			//std::cout << "Now event is: " << std::to_string(InputHandler::spawning) << "\n";
			InputHandler::spawning = false;
			
		}
		else {
			//std::cout << "Now event is: " << InputHandler::spawning << "\n";
			InputHandler::spawning = false;

		}

		populateMatchingEntities();

		//=================================================== INSTANCING LOGIC ===========================================================//
		if (entityCount >= COUNT_TO_SWITCH_TO_INSTANCING) {
			shaderDataArr.clear();
			for (std::size_t i{}; i < matchingEntities.size(); ++i) {
				size_t index = matchingEntities[i];
				xformObj objData;
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(index);
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(index);
				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(index);
				xformMatrixComponentType xformMatrixData = componentFactory.getComponentData<xformMatrixComponentType>(index);
				//added
				//textComponentType textData = componentFactory.getComponentData<textComponentType>(i);

				//textureType& texture = assetsManager.getAsset<textureType>(texData.textureName);

				glm::mat4 glmXformData{};
				Matrix4x4::convertToGLM(xformMatrixData.xformMatrix, glmXformData);
				objData.transform = glm::transpose(glmXformData);

				std::string positionData = "For " + std::to_string(index) + " Position: " + std::to_string(posData.pos.x);
				positionData += ", " + std::to_string(posData.pos.y);
				positionData += " Scale: " + std::to_string(xformData.scale.x) + ", " + std::to_string(xformData.scale.y);
				positionData += " Rotation: " + std::to_string(xformData.rotation);
				pngDebug::output(positionData, true);

				objData.color = glm::vec4(colorData.r, colorData.g, colorData.b, 1.0f);

				//objData.textureID = texture.id;

				shaderDataArr.push_back(objData);
					
			}
		}		
		if (entityCount > 0) {
			// Update the buffer data for adding / removing entities
			glNamedBufferSubData(shaderDataBuffer, 0, shaderDataArr.size() * sizeof(xformObj), shaderDataArr.data());
		}
		//=================================================== INSTANCING LOGIC ===========================================================//
		//clearFrameBufferColor();
		clearFrameBufferColor();

		render();
		//clearFrameBufferColor();

		displayFrameBuffer(frameBufferTexture);
#ifdef ENABLE_EDITOR

#else 
		if (oldWidth != GLHelper::width || oldHeight != GLHelper::height) {
			oldWidth = GLHelper::width;
			oldHeight = GLHelper::height;
			createSquareMesh();
			rescaleFrameBuffer(frameBufferTexture);
		}
			
		

#endif
		// Sends game frame to imgui to render as texture

		//engineType::setTextureID(colorPickingFrameBufferTexture);
		
		
		

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	//=================================================== OBJECT PICKING BUFFER SETTINGS ===========================================================//
	void editorRenderingSystemType::renderColorPicker() {
		GLenum err;
		glDisable(GL_CULL_FACE);      // Disable face culling to ensure lines are visible
		glEnable(GL_DEPTH_TEST);       // Enable depth testing if not already enabled
		shaderType& colorPickerShader = assetsManager.getAsset<shaderType>("Basic_Color_Picker");


		glBindFramebuffer(GL_FRAMEBUFFER, colorPickingFrameBuffer);

 
		glClearColor(1.f, 1.f, 1.f, 0.5f);  // Set background color (RGBA)
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Clear the screen with the background color
		glBindVertexArray(squareMesh.vao);
		glUseProgram(colorPickerShader.id);  // Activate the shader program before rendering



		// Set uniform locations once
		GLint projUniformLocation = glGetUniformLocation(colorPickerShader.id, "projection");
		GLint modelUniformLocation = glGetUniformLocation(colorPickerShader.id, "model");
		GLint colorCPickerLocation = glGetUniformLocation(colorPickerShader.id, "objectColor");

		
		glm::mat4 vp = engineType::projectionMatrix() * engineType::viewMatrix();

		glUniformMatrix4fv(projUniformLocation, 1, GL_FALSE, glm::value_ptr(vp));

		for (size_t i = 0; i < matchingEntities.size(); i++) {


			size_t index = matchingEntities[i];
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(index);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(index);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(index);
			xformMatrixComponentType xformMatrixData = componentFactory.getComponentData<xformMatrixComponentType>(index);

			glm::mat4 glmXformData{};
			Matrix4x4::convertToGLM(xformMatrixData.xformMatrix, glmXformData);
			glmXformData = glm::transpose(glmXformData);
			glUniformMatrix4fv(modelUniformLocation, 1, GL_FALSE, glm::value_ptr(glmXformData));

			glm::vec3 objectColor{};
			encodeEntityIDToColor(index, objectColor.r, objectColor.g, objectColor.b);


			glUniform3fv(colorCPickerLocation, 1, glm::value_ptr(objectColor));

			glDrawElements(GL_TRIANGLES, squareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
			while (((err = glGetError())) != GL_NO_ERROR) {
				pngDebug::output("OpenGL error when rendering 2");
			}
		}

	//=================================================== COLOR PICKING LOGIC ===========================================================//
		//entityType clickedID = decodeColorToEntityID(objectColor.r, objectColor.g, objectColor.b);

		//if (InputHandler::isLMouseReleased) {
		//	double xpos, ypos;
		//	InputHandler::getScenePosition(xpos, ypos);
		//	entityType clickedID = getEntityUnderMouse(xpos, ypos, GLHelper::height, colorPickingFrameBufferTexture);
		//	if (componentFactory.entityIsValid(clickedID)) {
		//		HUDSystem::setSelectedEntity(clickedID);
		//	}
		//	//std::cout << "Clicked ID: " << clickedID << std::endl;
		//	InputHandler::isLMouseReleased = false;
		//}
		

		glUseProgram(0);
		glActiveTexture(GL_TEXTURE0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	//=================================================== COLOR PICKING LOGIC ===========================================================//

	glm::vec4 getSpriteSheetCoords(int currentIndex, int totalCols, int totalRows) {
		// Ensure currentIndex is within the valid range
		int totalFrames = totalCols * totalRows;
		currentIndex = currentIndex % totalFrames;  // Wrap around if currentIndex exceeds totalFrames

		// In column-major order: first increment the row, then column
		int currentCol = currentIndex % totalCols;  // Column (horizontal position)
		int currentRow = currentIndex / totalCols;  // Row (vertical position)

		// Compute UV coordinates
		float spriteWidth = 1.0f / totalCols;   // Width of a single sprite
		float spriteHeight = 1.0f / totalRows;  // Height of a single sprite

		// UV coordinates (bottom-left origin for OpenGL)
		float u1 = currentCol * spriteWidth;        // Left
		float v1 = currentRow * spriteHeight;       // Bottom (not Top!)

		float u2 = u1 + spriteWidth;                // Right
		float v2 = v1 + spriteHeight;               // Top (not Bottom!)

		//if (totalRows == 1) {
		//	std::cout << "currentCol: " << currentCol << " currentRow: " << currentRow << std::endl;
		//	std::cout << "UV Coordinates (u1, v1, u2, v2): " << u1 << ", " << v1 << ", " << u2 << ", " << v2 << std::endl;
		//}

		// OpenGL flips textures vertically, so invert Y by swapping v1 and v2
		return glm::vec4(u1, v2, u2, v1); // Note: swapped v1 and v2 to correctly flip along the Y-axis.
	}


	//=================================================== OBJECT PICKING BUFFER SETTINGS ===========================================================//

	
	void renderingSystemType::render() {
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
		//glClearColor(0.180f, 0.180f, 0.180f, 1.0f);  // Set background color (RGBA)
		glClearColor(0.f, 0.f, 0.f, 0.f);
		//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Clear the screen with the background color

		
		//=================================================== BACKGROUND RENDERING ===========================================================//
		// Render the background quad
		textureType& texture = assetsManager.getAsset<textureType>("WorldMap");
		glBindTextureUnit(1, texture.id); // whenever u load a texture, you slot the texture.id into a texture unit slot ( ranges from 0 - 31)
		GLenum err;
		
		glBindVertexArray(baseQuadVAO);
		if (currentContextType::getInstance().getEditorContext().hasBackground) {
			shaderType bgShader = assetsManager.getAsset<shaderType>("Background");
			CHECK_GL_ERROR(glUseProgram(bgShader.id));

			// Bind the background texture
			glActiveTexture(GL_TEXTURE0);
			
			CHECK_GL_ERROR(glBindTexture(GL_TEXTURE_2D, texture.id));

			glUniform1i(glGetUniformLocation(bgShader.id, "Black_Texture"), 0);
			glUniform1i(glGetUniformLocation(bgShader.id, "flipVertical"), false);
			CHECK_GL_ERROR(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
		}
		//=================================================== BACKGROUND RENDERING ===========================================================//


		//=================================================== INSTANCING RENDERING ===========================================================//
		shaderType& InstShader = assetsManager.getAsset<shaderType>("Instancing_Sprite"); //For basic solo draw calls
		glUseProgram(InstShader.id);  // Activate the shader program before rendering
		// Update the maxInstance uniform every frame
		GLint maxInstanceLocation = glGetUniformLocation(InstShader.id, "maxInstance");
		GLint projLocation = glGetUniformLocation(InstShader.id, "projection");

		glUniform1i(maxInstanceLocation, static_cast<GLint>(entityCount));
		glUniformMatrix4fv(projLocation, 1, GL_FALSE, glm::value_ptr(projection));

		//Draw squareMesh
		glBindVertexArray(squareMesh.vao);
		//Use instancing if entityCount is high enough
		if (entityCount >= COUNT_TO_SWITCH_TO_INSTANCING) {
			textureType instancingTex = assetsManager.getAsset<textureType>("Tile_Aries_Fill");
			CHECK_GL_ERROR(glUseProgram(InstShader.id));

			// Bind the background texture
			glActiveTexture(GL_TEXTURE0);
			CHECK_GL_ERROR(glBindTexture(GL_TEXTURE_2D, instancingTex.id));

			glUniform1i(glGetUniformLocation(InstShader.id, "instTex"), 0);
			glDrawElementsInstanced(GL_TRIANGLES, static_cast<GLsizei>(squareMesh.idxCount), GL_UNSIGNED_SHORT, NULL, static_cast<GLint>(entityCount));
	
			glBindTexture(GL_TEXTURE_2D, 0);  // Unbind texture

		}
		//=================================================== INSTANCING RENDERING ===========================================================//

		//=================================================== NON-INSTANCING RENDERING ===========================================================//
		//Use standard glDrawElements if entityCount is low enough
		else if (entityCount < COUNT_TO_SWITCH_TO_INSTANCING && entityCount) {
			
			shaderType& basicShader = assetsManager.getAsset<shaderType>("Basic_Sprite"); //For basic solo draw calls
			shaderType& alphaShader = assetsManager.getAsset<shaderType>("Basic_Sprite_Alpha"); //For basic solo draw calls

			// Configure OpenGL states for line rendering

			//glLineWidth(2.0f);            // Set a visible line width
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			glDisable(GL_CULL_FACE);      // Disable face culling to ensure lines are visible
			glEnable(GL_DEPTH_TEST);       // Enable depth testing if not already enabled
			glUseProgram(alphaShader.id);  // Activate the shader program before rendering

			glBindVertexArray(squareMesh.vao);

			// Set uniform locations once
			GLint soloProjLocation = glGetUniformLocation(alphaShader.id, "projection");
			GLint modelLocation = glGetUniformLocation(alphaShader.id, "model");
			GLint textureLocation = glGetUniformLocation(alphaShader.id, "instTex");
			GLint textureSamplerLocation = glGetUniformLocation(alphaShader.id, "instTexSampler");
			GLint alphaLocation = glGetUniformLocation(alphaShader.id, "alpha");

			glUniform1i(textureSamplerLocation, 0); // Texture unit 0


			glm::mat4 vp = engineType::projectionMatrix() * engineType::viewMatrix();

			glUniformMatrix4fv(soloProjLocation, 1, GL_FALSE, glm::value_ptr(vp));


			shaderType& basicColored = assetsManager.getAsset<shaderType>("Basic_Colored"); //For debug solo draw calls


			GLint projColoredLocation = glGetUniformLocation(basicColored.id, "projection");
			GLint modelColoredLocation = glGetUniformLocation(basicColored.id, "model");


			std::vector<glm::vec4> instanceTexCoords; // Only used for instancing, for non-instanced rendering we use standard tex coords

			for (size_t i = 0; i < matchingEntities.size(); i++) {
				size_t index = matchingEntities[i];
				//================ BATCH RENDERING ================//

				//std::string fps = "FPS: " + std::string(globalFps);
				//RenderBatch::DrawString(fps, glm::vec2(-15.f, 5.f),
				//	glm::vec2(10.f, 10.f),
				//	glm::vec4(0.66, 0.55, 0.23, 1), 27, 1, 0.05f);

				// Sends game frame to imgui to render as texture
					if (componentFactory.hasComponent<textComponentType>(index)
						&& componentFactory.hasComponent<positionComponentType>(index)
						&& componentFactory.hasComponent<xformComponentType>(index)
						&& componentFactory.hasComponent<colorComponentType>(index))
					{
						RenderBatch::BeginBatch();
						textComponentType text = componentFactory.getComponentData<textComponentType>(index);
						positionComponentType pos = componentFactory.getComponentData<positionComponentType>(index);
						xformComponentType scale = componentFactory.getComponentData<xformComponentType>(index);
						colorComponentType color = componentFactory.getComponentData<colorComponentType>(index);
						xformMatrixComponentType xformMatrixData = componentFactory.getComponentData<xformMatrixComponentType>(index);


						// Scaling the value to fit 

						glm::vec2 glmPos = { pos.pos.x , pos.pos.y };
						glm::vec2 glmScale = { scale.scale.x, scale.scale.y };
						glm::vec4 glmColor = { color.r, color.g, color.b, color.a };

						glm::mat4 vpp = engineType::projectionMatrix() * engineType::viewMatrix();
						glm::mat4 glmXformData{};
						Matrix4x4::convertToGLM(xformMatrixData.xformMatrix, glmXformData);
						glmXformData = glm::transpose(glmXformData);

						RenderBatch::DrawString(text.text, glm::vec2(0, 0),
							glm::vec2(glmScale.x, glmScale.y),
							glm::vec4(color.r, color.g, color.b, color.a), 27, vpp, glmXformData);
						RenderBatch::EndBatch();
						RenderBatch::Flush();
						continue;
					}
				//================ BATCH RENDERING ================//

				glUseProgram(alphaShader.id);  // Activate the shader program before rendering

				glBindVertexArray(squareMesh.vao);
				//xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(index);
				//positionComponentType posData = componentFactory.getComponentData<positionComponentType>(index);
				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(index);
				xformMatrixComponentType xformMatrixData = componentFactory.getComponentData<xformMatrixComponentType>(index);
				textureComponentType textureData = componentFactory.getComponentData<textureComponentType>(index);
				if (textureData.textureName == "") {
					continue;
				}
				textureType spriteTex = assetsManager.getAsset<textureType>(textureData.textureName);

				glm::mat4 glmXformData{};
				Matrix4x4::convertToGLM(xformMatrixData.xformMatrix, glmXformData);
				glmXformData = glm::transpose(glmXformData);

				//std::string positionData = "For " + std::to_string(index) + " Position: " + std::to_string(posData.pos.x);
				//positionData += ", " + std::to_string(posData.pos.y);
				//positionData += " Scale: " + std::to_string(xformData.scale.x) + ", " + std::to_string(xformData.scale.y);
				//positionData += " Rotation: " + std::to_string(xformData.rotation);
				//pngDebug::output(positionData, true);
				bool hasSpriteSheet = componentFactory.hasComponent<spriteSheetComponentType>(index);
				bool hasController = componentFactory.hasComponent<animatorComponentType>(index);
				bool toPlaySS = true;
				if (hasController) {
					animatorComponentType animationData = componentFactory.getComponentData<animatorComponentType>(index);
					toPlaySS = animationData.toPlay;
				}
				glm::vec4 texCoords = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);  // Default texture coordinates

				if (hasSpriteSheet && hasController && toPlaySS) {
					animatorComponentType animationData = componentFactory.getComponentData<animatorComponentType>(index);
					controllerAssetType controllerData = assetsManager.getAsset<controllerAssetType>(animationData.controller);

					if (controllerData.states.empty()) {
						continue;
					}
					std::string ssName{};
					int ssID{};
					// Update the texture coordinates for sprite sheet rendering (e.g., select specific part of the texture)
					if (currentContextType::getInstance().getSceneContext().currState() == testSceneStateType::kStop
						//|| currentContextType::getInstance().getSceneContext().currState() == testSceneStateType::kPause
						) {
						animationClipAssetType clipData = assetsManager.getAsset<animationClipAssetType>(controllerData.states[0].animationClip);
						ssName = clipData.spriteSheetName;
						ssID = 0;
					}
					else {
					
						spriteSheetComponentType spriteSheetData = componentFactory.getComponentData<spriteSheetComponentType>(index);
						if (spriteSheetData.spriteSheetName == "") {
							continue;
						}
						ssName = spriteSheetData.spriteSheetName;
						ssID = spriteSheetData.spriteSheetID;
					}

					spriteSheetType ssData = assetsManager.getAsset<spriteSheetType>(ssName);

					spriteTex = ssData.spriteSheetTexture;
					/*std::cout << "ssTexture ID: " << ssData.spriteSheetTexture.id;
					std::cout << "ssTexture Width and Height: " << ssData.spriteSheetTexture.width << ", " << ssData.spriteSheetTexture.height << "\n";*/
					// Example: assume spriteSheetData contains the portion of the texture to use
					//texCoords = glm::vec4(0.0f, 0.0f, 0.5f, 0.5f);; // Example texCoords coming from spriteSheetComponentType
					//std::cout << "SS Name: " << spriteSheetData.spriteSheetName << "\n";
					//std::cout << "SSID: " << spriteSheetData.spriteSheetID << "\n";
					texCoords = getSpriteSheetCoords(ssID, ssData.columns, ssData.rows);
					//std::cout << "TexCoords: " << texCoords.x << ", " << texCoords.y << ", " << texCoords.z << ", " << texCoords.w << "\n";
				}
				//Add alpha to tex
				glUniform1f(alphaLocation, colorData.a);

				glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(glmXformData));
				glUniform4fv(textureLocation, 1, glm::value_ptr(texCoords)); // Send texture coordinates
				glActiveTexture(GL_TEXTURE0);
				
				glBindTexture(GL_TEXTURE_2D, spriteTex.id);

				glDrawElements(GL_TRIANGLES, squareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
				while ((err = glGetError()) != GL_NO_ERROR) {
					pngDebug::output("OpenGL error when rendering TRIANGLES");
				}
		//=================================================== NON-INSTANCING RENDERING ===========================================================//

				if (currentContextType::getInstance().getEditorContext().hasDebug) {
					//Draw debug lines

					glUseProgram(basicColored.id);  // Activate the shader program before rendering
					glBindVertexArray(debugSquareMesh.vao);

					glUniformMatrix4fv(modelColoredLocation, 1, GL_FALSE, glm::value_ptr(glmXformData));
					glUniformMatrix4fv(projColoredLocation, 1, GL_FALSE, glm::value_ptr(vp));
					glDrawElements(GL_LINE_LOOP, debugSquareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);

					glUseProgram(basicShader.id);
					glBindVertexArray(squareMesh.vao);
					
				}	

			}

			
			while ((err = glGetError()) != GL_NO_ERROR) {
				//std::cerr << "OpenGL error: " << err << std::endl;
				pngDebug::output("OpenGL error when rendering");

			}
		//=================================================== DEBUG DRAWING ===========================================================//

		}


		
		glUseProgram(0);
		glBindVertexArray(0);
	}

	void renderingSystemType::clearFrameBufferColor() {
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  // Set background color (RGBA)
		//glClearColor(1.f, 0.f, 0.f, 1.f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Clear the screen with the background color
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void renderingSystemType::populateMatchingEntities() {
		//System gets each entity's data based on matching signature
		entityCount = 0;
		matchingEntities.clear();
		size_t maxEntity = componentFactory.getMaxEntity();
		for (std::size_t i{}; i < maxEntity; ++i) {
			if (componentFactory.entityIsActive(i) && ((getSignature() & componentFactory.getSignature(i)) == getSignature() ||
				componentFactory.hasComponent<textComponentType>(i))) {
				entityCount++;
				matchingEntities.push_back(i);
			}
			if (entityCount == componentFactory.getEntityCount()) {
				break;
			}
		}

		std::sort(matchingEntities.begin(), matchingEntities.end(), [this](const auto& entityA, const auto& entityB) {
			size_t zA = componentFactory.getComponentData<positionComponentType>(entityA).layer;
			size_t zB = componentFactory.getComponentData<positionComponentType>(entityB).layer;
			return zA < zB;
			});


	}

	bool renderingSystemType::getFade() {
		return fadeIn;
	}
	void renderingSystemType::toggleFade() {
		fadeIn = !fadeIn;
	}
	void renderingSystemType::drawFadeInOut() {
		GLuint err;
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
		shaderType basicSpriteAlpha = assetsManager.getAsset<shaderType>("Basic_Sprite_Alpha");
		textureType fadeTexture = assetsManager.getAsset<textureType>("Black_Texture");
		sceneContextType& sceneContext = currentContextType::getInstance().getSceneContext();
		float alpha = static_cast<float>(sceneContext.accumulatedTransTime / sceneContext.getTransitionTime());
		audioType currBGMAudio = assetsManager.getAsset<audioType>("MainBGM");

		int bgmChannelId = audioSystemType::getChannelIdBySoundAsset(currBGMAudio.sound);
	//	static bool fadeIn = true;
		//????? MOve to Audio????
		if (sceneContext.getTransitionState() == transitionStateType::kOnExit) {
			audioSystemType::setChannelVolume(bgmChannelId, audioSystemType::getBGM() * (1 - alpha), currBGMAudio.volume);
		}
		else {
			audioSystemType::setChannelVolume(bgmChannelId, audioSystemType::getBGM() * (1 - alpha), currBGMAudio.volume);
		}

		glUseProgram(basicSpriteAlpha.id);

		glBindVertexArray(squareMesh.vao);
		// Set uniform locations once
		GLint soloProjLocation = glGetUniformLocation(basicSpriteAlpha.id, "projection");
		GLint modelLocation = glGetUniformLocation(basicSpriteAlpha.id, "model");
		GLint textureLocation = glGetUniformLocation(basicSpriteAlpha.id, "instTex");
		GLint alphaLocation = glGetUniformLocation(basicSpriteAlpha.id, "alpha");

		glUniform1i(textureLocation, 0); // Texture unit 0
		glUniform1f(alphaLocation, alpha);


		glm::mat4 vp = glm::mat4(1.0f);
		glUniformMatrix4fv(soloProjLocation, 1, GL_FALSE, glm::value_ptr(vp));
		vp = glm::scale(vp, glm::vec3(3.0f, 3.0f, 1.0f));
		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(vp));

		glActiveTexture(GL_TEXTURE0);
				
		glBindTexture(GL_TEXTURE_2D, fadeTexture.id);
		glDrawElements(GL_TRIANGLES, squareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
		while (((err = glGetError())) != GL_NO_ERROR) {
			pngDebug::output("OpenGL error when rendering TRIANGLES");
		}
		
		glUseProgram(0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}


	void editorRenderingSystemType::init() {
		renderingSystemType::init();
		setupColorPickingFrameBuffer();
		//createLineAxisBuffer();
		renderingSystemType:: createDebuggingLinesMesh();
		currentContextType::getInstance().getEditorContext().gameTextureID = frameBufferTexture;

		// Register onKeyPress as a listener for KeyEvent
		InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), onObjectSpawn);

		InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), [this](const InputEvents::Event& event) {
			if (const auto* mouseEvent = dynamic_cast<const InputEvents::MouseButtonEvent*>(&event)) {
				if (mouseEvent->button == GLFW_MOUSE_BUTTON_LEFT && InputHandler::isMouseInScene && currentContextType::getInstance().getSceneContext().currState() == testSceneStateType::kStop){
					double xpos{}, ypos{};
					InputHandler::getScenePosition(xpos, ypos);
					entityType clickedID = getEntityUnderMouse(static_cast<int>(xpos), static_cast<int>(ypos), GLHelper::height, colorPickingFrameBufferTexture);
					if (InputEvents::MouseButtonEvent::isMouseButtonClicked(mouseEvent->button)) {
						//Set new entity 
						if (componentFactory.entityIsValid(clickedID))
							HUDSystem::setSelectedEntity(clickedID);
					}
					
					if (mouseEvent->action == InputEvents::Action::PRESS) {

						InputHandler::isEntityDragging = clickedID == HUDSystem::getSelectedEntity() ? true : false;
					}
					else if (mouseEvent->action == InputEvents::Action::RELEASE) {
						InputHandler::isEntityDragging = false;
					}
				}

			}
		});
		//InputHandler::dispatcher.registerListener(typeid(InputEvents::MouseButtonEvent), onLMouseReleaseSelectingEntity);

	}

	void editorRenderingSystemType::update() {
		populateMatchingEntities();
		renderingSystemType::clearFrameBufferColor();
		editorRenderingSystemType::renderColorPicker();
		editorRenderingSystemType::renderLinesOnAxis();
		renderingSystemType::render();

		
		//drawSelectedEntityOutline(HUDSystem::getSelectedEntity());
		//static bool prevValue = true;
		if (currentContextType::getInstance().getSceneContext().getTransitionState() != transitionStateType::kNone) {
			//renderingSystemType::drawFadeInOut();
		}
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

	}

	//void editorRenderingSystemType::render() {
	//	renderingSystemType::render();
	//}

	void editorRenderingSystemType::terminate() {
		renderingSystemType::terminate();
	}

	void editorRenderingSystemType::drawSelectedEntityOutline(entityType entityID) {
		if (componentFactory.entityIsValid(entityID) && componentFactory.entityIsActive(entityID)) {
			xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(entityID);
			positionComponentType posData = componentFactory.getComponentData<positionComponentType>(entityID);
			colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(entityID);
			xformMatrixComponentType xformMatrixData = componentFactory.getComponentData<xformMatrixComponentType>(entityID);
			textureComponentType textureData = componentFactory.getComponentData<textureComponentType>(entityID);

			glm::mat4 glmXformData{};
			Matrix4x4::convertToGLM(xformMatrixData.xformMatrix, glmXformData);
			glmXformData = glm::transpose(glmXformData);

			shaderType basicColored = assetsManager.getAsset<shaderType>("Basic_Colored");
				GLint projColoredLocation = glGetUniformLocation(basicColored.id, "projection");
				GLint modelColoredLocation = glGetUniformLocation(basicColored.id, "model");
				//Draw debug lines
				glm::mat4 vp = engineType::projectionMatrix() * engineType::viewMatrix();
				glDisable(GL_LINE_SMOOTH);
				glLineWidth(5.0f);

				glUseProgram(basicColored.id);  // Activate the shader program before rendering
				glBindVertexArray(debugSquareMesh.vao);

				glUniformMatrix4fv(modelColoredLocation, 1, GL_FALSE, glm::value_ptr(glmXformData));
				glUniformMatrix4fv(projColoredLocation, 1, GL_FALSE, glm::value_ptr(vp));
				glDrawElements(GL_LINE_LOOP, debugSquareMesh.idxCount, GL_UNSIGNED_SHORT, NULL);

				glUseProgram(0);
				//glBindVertexArray(squareMesh.vao);

			
		}
	}

	void renderingSystemType::displayFrameBuffer(GLuint framebufferTexture) {
		// Bind the default framebuffer
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// Clear the framebuffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Add GL_DEPTH_BUFFER_BIT if depth is used

		// Set the viewport to match the screen dimensions
		//glViewport(0, 0, GLHelper::width, GLHelper::height);

		//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, static_cast<GLsizei>(GLHelper::width), static_cast<GLsizei>(GLHelper::height), 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
		// Bind the framebuffer texture to texture unit 1
		glBindTextureUnit(1, framebufferTexture);

		// Use the shader program
		shaderType fbShader = assetsManager.getAsset<shaderType>("Background");
		glUseProgram(fbShader.id);

		// Set the sampler uniform to use texture unit 1
		GLint backgroundTexLoc = glGetUniformLocation(fbShader.id, "backgroundTexture");
		glUniform1i(glGetUniformLocation(fbShader.id, "flipVertical"), true);
		if (backgroundTexLoc != -1) {
			glUniform1i(backgroundTexLoc, 1);
		}
		else {
			pngDebug::output("Uniform location for backgroundTexture not found");
		}

		// Render the fullscreen quad
		glBindVertexArray(baseQuadVAO);
		stbi_set_flip_vertically_on_load(true);

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		// Unbind VAO and texture for safety
		glBindVertexArray(0);
		glBindTexture(GL_TEXTURE_2D, 0);

		// Check for OpenGL errors
		GLenum err;
		while ((err = glGetError()) != GL_NO_ERROR) {
			pngDebug::output("OpenGL error when rendering framebuffer");
		}
	}

	void editorRenderingSystemType::encodeEntityIDToColor(entityType entityID, float& r, float& g, float& b) {
		r = ((entityID & 0x000000FF) >> 0) / 255.f;
		g = ((entityID & 0x0000FF00) >> 8) / 255.f;
		b = ((entityID & 0x00FF0000) >> 16) / 255.f;
	}

	entityType editorRenderingSystemType::decodeColorToEntityID(float r, float g, float b) {
		return static_cast<entityType>(
			(static_cast<unsigned int>(r) << 0) |  // Red is the least significant byte
			(static_cast<unsigned int>(g) << 8) |  // Green is the middle byte
			(static_cast<unsigned int>(b) << 16)   // Blue is the most significant byte
			);
	}

	entityType editorRenderingSystemType::getEntityUnderMouse(int mouseX, int mouseY, int screenHeight, GLuint pickingTexture) {
		(void)pickingTexture;
		GLubyte pixelData[3] = { 0, 0, 0 };

		// Bind the picking texture for reading
		glBindFramebuffer(GL_FRAMEBUFFER, colorPickingFrameBuffer);
		//std::cout << "Color: " << pixelData[0] << ", " << pixelData[1] << ", " << pixelData[2] << "\n";

		// Read the pixel data under the mouse cursor
		glReadPixels(mouseX, screenHeight - mouseY - 1, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixelData);
		GLenum err = glGetError();
		while (((err = glGetError())) != GL_NO_ERROR) {
			pngDebug::output("OpenGL error reading color");
		}
		//std::cout << "Color: " << (int)pixelData[0] << ", " << (int)pixelData[1] << ", " << (int)pixelData[2] << std::endl;
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// Decode the color back into an entity ID
		return decodeColorToEntityID(pixelData[0], pixelData[1], pixelData[2]);
	}

	void editorRenderingSystemType::renderLinesOnAxis() {
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);

			//glLineWidth(2.f);
		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			glm::mat4 glmModelMatrix(1.f);

			shaderType basicColored = assetsManager.getAsset<shaderType>("Basic_Colored");
			GLint projColoredLocation = glGetUniformLocation(basicColored.id, "projection");
			GLint modelColoredLocation = glGetUniformLocation(basicColored.id, "model");
			//Draw debug lines
			//glm::mat4 vp = engineType::projectionMatrix() * glm::transpose(engineType::viewMatrix());
			glm::mat4 vp = engineType::projectionMatrix() * engineType::viewMatrix();

			GLuint err;
			glUseProgram(basicColored.id);  // Activate the shader program before rendering
			glBindVertexArray(lineMesh.vao);
			while ((err = glGetError()) != GL_NO_ERROR) {
				pngDebug::output("OpenGL error when rendering 1");
			}
			glUniformMatrix4fv(modelColoredLocation, 1, GL_FALSE, glm::value_ptr(glmModelMatrix));
			while ((err = glGetError()) != GL_NO_ERROR) {
				pngDebug::output("OpenGL error when rendering 2");
			}
			glUniformMatrix4fv(projColoredLocation, 1, GL_FALSE, glm::value_ptr(vp));
			while ((err = glGetError()) != GL_NO_ERROR) {
				pngDebug::output("OpenGL error when rendering 3");
			}
			glDrawElements(GL_LINES, lineMesh.idxCount, GL_UNSIGNED_SHORT, NULL);
			while ((err = glGetError()) != GL_NO_ERROR) {
				pngDebug::output("OpenGL error when rendering 4");
			}
			glUseProgram(0);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);


	}

	void editorRenderingSystemType::createLineAxisBuffer() {
		std::vector<glm::vec2> debugOuterPos = {
			glm::vec2(-1000.0f, 0.0f), glm::vec2(1000.0f, 0.0f),  // X-axis
			glm::vec2(0.0f, -1000.0f), glm::vec2(0.0f, 1000.0f)   // Y-axis
		};
		std::vector<glm::vec3> debugClr = {
			glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), // White
			glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f)  // White
		};

		// Indices
		unsigned short idx[] = { 0, 1, 2, 3 };

		lineMesh.idxCount = 4;
		// Create VBO
		glCreateBuffers(1, &lineMesh.vbo);
		glNamedBufferStorage(
			lineMesh.vbo,
			(sizeof(glm::vec2) * debugOuterPos.size()) + (sizeof(glm::vec3) * debugClr.size()),
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);
		glNamedBufferSubData(lineMesh.vbo, 0, debugOuterPos.size() * sizeof(glm::vec2), debugOuterPos.data());
		glNamedBufferSubData(
			lineMesh.vbo,
			debugOuterPos.size() * sizeof(glm::vec2),
			sizeof(glm::vec3) * debugClr.size(),
			debugClr.data()
		);

		// Create VAO
		glCreateVertexArrays(1, &lineMesh.vao);

		// Vertex position attribute
		glEnableVertexArrayAttrib(lineMesh.vao, 8);
		glVertexArrayVertexBuffer(lineMesh.vao, 3, lineMesh.vbo, 0, sizeof(glm::vec2));
		glVertexArrayAttribFormat(lineMesh.vao, 8, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(lineMesh.vao, 8, 3);

		// Vertex color attribute
		glEnableVertexArrayAttrib(lineMesh.vao, 9);
		glVertexArrayVertexBuffer(lineMesh.vao, 4, lineMesh.vbo, debugOuterPos.size() * sizeof(glm::vec2), sizeof(glm::vec3));
		glVertexArrayAttribFormat(lineMesh.vao, 9, 3, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(lineMesh.vao, 9, 4);

		// Create EBO
		glCreateBuffers(1, &lineMesh.ebo);
		glNamedBufferStorage(lineMesh.ebo, sizeof(idx), idx, GL_DYNAMIC_STORAGE_BIT);
		glVertexArrayElementBuffer(lineMesh.vao, lineMesh.ebo);

		glBindVertexArray(0);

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

	void renderingSystemType::createSquareMesh() {
		// Define vertex position and color attributes
		std::array<glm::vec2, 4>pos{

			glm::vec2(-GLHelper::NDCWidth / 2.0f, GLHelper::NDCHeight / 2.0f),  // Top-left
			glm::vec2(-GLHelper::NDCWidth / 2.0f, -GLHelper::NDCHeight / 2.0f),  // Bottom-left
			glm::vec2(GLHelper::NDCWidth / 2.0f, -GLHelper::NDCHeight / 2.0f),  // Bottom-right
			glm::vec2(GLHelper::NDCWidth / 2.0f, GLHelper::NDCHeight / 2.0f)   // Top-right

			//glm::vec2(-0.5f, 0.5f), glm::vec2(-0.5f, -0.5f),
			//glm::vec2(0.5f, -0.5f), glm::vec2(0.5f, 0.5f)
		};

		std::array<glm::vec2, 4> clr = {
			glm::vec2(0.0f, 1.0f), glm::vec2(0.0f, 0.0f),
			glm::vec2(1.0f, 0.0f), glm::vec2(1.0f, 1.0f)
		};

		constexpr unsigned short idx[6]{ 0, 1, 2, 2, 3, 0 };

		squareMesh.idxCount = 6;

		glCreateBuffers(1, &squareMesh.vbo);
		glNamedBufferStorage(squareMesh.vbo, (sizeof(glm::vec2) * pos.size()) + (sizeof(glm::vec2) * clr.size()), nullptr, GL_DYNAMIC_STORAGE_BIT);


		glNamedBufferSubData(squareMesh.vbo, 0, pos.size() * sizeof(glm::vec2), pos.data());
		glNamedBufferSubData(squareMesh.vbo, 4 * sizeof(glm::vec2), sizeof(glm::vec2) * clr.size(), clr.data());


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
		glVertexArrayVertexBuffer(squareMesh.vao, 4, squareMesh.vbo, sizeof(glm::vec2) * pos.size(), sizeof(glm::vec2));
		glVertexArrayAttribFormat(squareMesh.vao, 9, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(squareMesh.vao, 9, 4);

		glCreateBuffers(1, &squareMesh.ebo);
		glNamedBufferStorage(squareMesh.ebo, 6 * sizeof(unsigned short), idx, GL_DYNAMIC_STORAGE_BIT);

		glVertexArrayElementBuffer(squareMesh.vao, squareMesh.ebo);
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
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		/*glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);*/
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		// Attach the texture to the framebuffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, frameBufferTexture, 0);

		// Passes the texture ID to the engine for imgui display

		// Check for completeness
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			pngDebug::output("OpenGL frame buffer failed");
		}
		glBindFramebuffer(GL_FRAMEBUFFER, 0); // Unbind
	}
	void renderingSystemType::rescaleFrameBuffer(GLuint h) {
		(void)h;
		// Bind the framebuffer
		//glViewport(0, 0, GLHelper::width, GLHelper::height);
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
		
		// Resize the texture attachment
		glBindTexture(GL_TEXTURE_2D, frameBufferTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(GLHelper::width), static_cast<GLsizei>(GLHelper::height), 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glBindTexture(GL_TEXTURE_2D, 0);
		
		// Reattach the texture and renderbuffer to the framebuffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, frameBufferTexture, 0);

		//glViewport(GLHelper::spacingW, 0, GLHelper::width, GLHelper::height);
	/*	static bool once = false;
		if (!once) {
			once = true;
			float camX{}, camY{};
			engineType::getCameraPosition(camX, camY);
			engineType::setCameraPosition(camX+200, camY);
		}*/
		//glViewport(0, 0, static_cast<GLsizei>(GLHelper::width), static_cast<GLsizei>(GLHelper::height));
	}

	void renderingSystemType::invalidate() {
		glDeleteFramebuffers(1, &frameBuffer);
		glDeleteTextures(1, &frameBufferTexture);

		glGenFramebuffers(1, &frameBuffer);

		// Makes any opengl calls automatically redirect to the frame buffer
		glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);

		// Create a texture to attach to the framebuffer
		glGenTextures(1, &frameBufferTexture);
		glBindTexture(GL_TEXTURE_2D, frameBufferTexture);

		GLint w = GLHelper::width, h = GLHelper::height;
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		/*glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);*/
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		// Attach the texture to the framebuffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, frameBufferTexture, 0);

		// Passes the texture ID to the engine for imgui display

		// Check for completeness
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			pngDebug::output("OpenGL frame buffer resize failed");
		}
		//glBindFramebuffer(GL_FRAMEBUFFER, 0); // Unbind

		//glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, frameBufferTexture, 0);
	}
	void editorRenderingSystemType::setupColorPickingFrameBuffer() {
		glGenFramebuffers(1, &colorPickingFrameBuffer);

		// Bind the color picking framebuffer
		glBindFramebuffer(GL_FRAMEBUFFER, colorPickingFrameBuffer);

		// Create texture for storing object IDs as colors
		glGenTextures(1, &colorPickingFrameBufferTexture);
		glBindTexture(GL_TEXTURE_2D, colorPickingFrameBufferTexture);

		GLint w = GLHelper::width, h = GLHelper::height;
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// Attach the texture to the framebuffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorPickingFrameBufferTexture, 0);



		// Create a renderbuffer for depth and stencil testing
		/*GLuint renderBuffer;
		glGenRenderbuffers(1, &renderBuffer);
		glBindRenderbuffer(GL_RENDERBUFFER, renderBuffer);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, renderBuffer);*/

		// Check for completeness
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			pngDebug::output("OpenGL color picking framebuffer failed");
		}

		glBindFramebuffer(GL_FRAMEBUFFER, 0); // Unbind
	}

	void renderingSystemType::createDebuggingLinesMesh() {
		// Define vertex position and color attributes

		std::array<glm::vec2, 4>debugOuterPos{
			//glm::vec2(-1.0f, 1.0f), glm::vec2(-0.5f, -1.0f),
			//glm::vec2(1.0f, -1.0f), glm::vec2(1.0f,1.0f)
			glm::vec2(-0.5f, 0.5f), glm::vec2(-0.5f, -0.5f),
			glm::vec2(0.5f, -0.5f), glm::vec2(0.5f, 0.5f)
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
		glVertexArrayAttribBinding(debugSquareMesh.vao, 9, 4);

		glCreateBuffers(1, &debugSquareMesh.ebo);
		glNamedBufferStorage(debugSquareMesh.ebo, 6 * sizeof(unsigned short), idx, GL_DYNAMIC_STORAGE_BIT);

		glVertexArrayElementBuffer(debugSquareMesh.vao, debugSquareMesh.ebo);
		glBindVertexArray(0);

	}

	

	
	



	void renderingSystemType::spawn2500Entities() {
		const size_t NO_ENTITY = 5001; // or any other value that represents "none"

		static bool entitiesSpawned = false;
		if (!entitiesSpawned) {
			for (int i = 0; i < 2500; i++) {
				entityType sqrEntityId{};
				sqrEntityId = componentFactory.addEntity();

				//Randomly generate pos for square	
				// 

				//float posX = getRandomFloat(-0.95f,0.95f);
				//float posY = getRandomFloat(-0.95f, 0.95f);

				float posX = getRandomFloat(-GLHelper::width / 2.f, GLHelper::width / 2.f);
				float posY = getRandomFloat(-GLHelper::height / 2.f, GLHelper::height / 2.f);


				float r = getRandomFloat(0.0f, 1.0f);
				float g = getRandomFloat(0.0f, 1.0f);
				float b = getRandomFloat(0.0f, 1.0f);

				Vector2DType posVec{ static_cast<float>(posX), static_cast<float>(posY) };
				positionComponentType pos{ posVec };
				componentFactory.setComponent<positionComponentType>(sqrEntityId, pos);

				//Color component
				colorComponentType color{ r, g, b, 1.0f };
				componentFactory.setComponent<colorComponentType>(sqrEntityId, color);

				//velocityComponentType velocity{ Vector2DType{0.0f, 0.0f} };
				//setComponent<velocityComponentType>(sqrEntityId, velocity);

				//float scalex = getRandomFloat(0.1f, 0.5f);
				//float scaley = getRandomFloat(0.1f, 0.5f);


				float scalex = getRandomFloat(0.5f, 2.f);
				float scaley = getRandomFloat(0.5f, 2.f);


				//xform component
				Vector2DType scaleVec{ scalex, scaley };
				float rotation = 0.0f;
				xformComponentType xform{ scaleVec,rotation };
				componentFactory.setComponent<xformComponentType>(sqrEntityId, xform);

				xformMatrixComponentType xformMatrix{};
				componentFactory.setComponent<xformMatrixComponentType>(sqrEntityId, xformMatrix);

				textureComponentType texture{};
				texture.textureName = "Tile_Cracked_Star_Fill";
				componentFactory.setComponent<textureComponentType>(sqrEntityId, texture);

				boxCollider2DComponentType boxCollider{};
				componentFactory.setComponent<boxCollider2DComponentType>(sqrEntityId, boxCollider);
			}
			entitiesSpawned = true;
		}
		else {
			size_t maxEntity = componentFactory.getMaxEntity();
			for (int i = 0; i < maxEntity; i++) {
				if ((getSignature() & componentFactory.getSignature(i)) == getSignature()) {
					componentFactory.removeEntity(i);
					HUDSystem::setSelectedEntity(NO_ENTITY);
				}
			}
			entitiesSpawned = false;
		}
	}

	void renderingSystemType::terminate() {

		RenderBatch::Shutdown();
		//Terminate the rendering system
				// Clean up shader.

		//RenderBatch::Shutdown();

		//temp

		{
			//glUseProgram(0);
			//glDeleteProgram(colShader.id);
			//glDeleteShader(colShader.vertId);
			//glDeleteShader(colShader.fragId);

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




