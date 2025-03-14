/*!************************************************************************
\file   Render
.cpp
\author Peh Jun Wei Gabriel, peh.j, 2301454
\par    peh.j@digipen.edu
\date   04/11/2024

\brief
This file implements the batch rendering

**************************************************************************/
/*
The RenderBatch class is responsible for managing OpenGL rendering batches, compiling and
linking shaders, and drawing textured quads and text strings on the screen. This file also
includes functions for reading shader source code, compiling shaders, and linking them into
a shader program.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
*/
/* End Header
*****************************************************************/

#include "RenderBatch.h"


namespace png {
	

	RenderData RenderBatch::s_Data;
	Stats RenderBatch::RenderStats;
	GLuint RenderBatch::ShaderProgam;
	int* RenderBatch::sampler2d;


	// Function to read shader code from a file
	std::string ReadShaderCode(const char* filePath) {
		std::ifstream shaderFile(filePath);
		std::stringstream shaderStream;

		if (shaderFile.is_open()) {
			shaderStream << shaderFile.rdbuf();
			shaderFile.close();
			return shaderStream.str();
		}
		else {
			std::cerr << "BR: Failed to open shader file: " << filePath << std::endl;
			return "";
		}
	}

	// Function to compile a shader and check for errors
	GLuint CompileShader(GLenum shaderType, const std::string& source) {
		GLuint shaderID = glCreateShader(shaderType);
		const char* src = source.c_str();
		glShaderSource(shaderID, 1, &src, nullptr);
		glCompileShader(shaderID);

		// Check for compilation errors
		GLint success;
		glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
		if (!success) {
			GLint logLength;
			glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &logLength);
			std::string log(logLength, ' ');
			glGetShaderInfoLog(shaderID, logLength, nullptr, &log[0]);
			std::cerr << "BR: Shader compilation error (" << shaderType << "): " << log << std::endl;
			glDeleteShader(shaderID);
			return 0;
		}

		return shaderID;
	}

	// Function to link shaders into a program and check for errors
	GLuint LinkProgram(GLuint vertexShaderID, GLuint fragmentShaderID) {
		GLuint programID = glCreateProgram();
		glAttachShader(programID, vertexShaderID);
		glAttachShader(programID, fragmentShaderID);
		glLinkProgram(programID);

		// Check for linking errors
		GLint success;
		glGetProgramiv(programID, GL_LINK_STATUS, &success);
		if (!success) {
			GLint logLength;
			glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &logLength);
			std::string log(logLength, ' ');
			glGetProgramInfoLog(programID, logLength, nullptr, &log[0]);
			std::cerr << "BR: Program linking error: " << log << std::endl;
			glDeleteProgram(programID);
			return 0;
		}

		// Detach shaders after linking (optional but good practice)
		glDetachShader(programID, vertexShaderID);
		glDetachShader(programID, fragmentShaderID);

		return programID;
	}

	// Function to create a shader program from vertex and fragment shader files
	GLuint CreateShaderProgram(const char* vertexFilePath, const char* fragmentFilePath) {
		// Read shader source code from files
		std::string vertexCode = ReadShaderCode(vertexFilePath);
		std::string fragmentCode = ReadShaderCode(fragmentFilePath);

		if (vertexCode.empty() || fragmentCode.empty()) {
			std::cerr << "BR: Failed to load shader files." << std::endl;
			return 0;
		}

		// Compile shaders
		GLuint vertexShaderID = CompileShader(GL_VERTEX_SHADER, vertexCode);
		GLuint fragmentShaderID = CompileShader(GL_FRAGMENT_SHADER, fragmentCode);

		if (vertexShaderID == 0 || fragmentShaderID == 0) {
			std::cerr << "BR: Shader compilation failed." << std::endl;
			return 0;
		}

		// Link shaders into a program
		GLuint programID = LinkProgram(vertexShaderID, fragmentShaderID);

		//// Cleanup
		//glDeleteShader(vertexShaderID);
		//glDeleteShader(fragmentShaderID);

		return programID;
	}

	void RenderBatch::Init() {
		sampler2d = new int[32];
		for (int i = 0; i < 32; i++)
			sampler2d[i] = i;

		ShaderProgam = CreateShaderProgram("../Extern/Assets/Shaders/BatchShader.vert", "../Extern/Assets/Shaders/BatchShader.frag");
		
		s_Data.QuadBuffer = new Vertex[MaxVertexCount];

		glCreateVertexArrays(1, &s_Data.QuadVA);
		glBindVertexArray(s_Data.QuadVA);

		glCreateBuffers(1, &s_Data.QuadVB);
		glBindBuffer(GL_ARRAY_BUFFER, s_Data.QuadVB);
		glBufferData(GL_ARRAY_BUFFER, MaxVertexCount * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

		// attrib for postion
		glEnableVertexArrayAttrib(s_Data.QuadVA, 0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)offsetof(Vertex, Position));

		// attrib for color
		glEnableVertexArrayAttrib(s_Data.QuadVA, 1);
		glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)offsetof(Vertex, Color));

		// attrib texCoord
		glEnableVertexArrayAttrib(s_Data.QuadVA, 2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)offsetof(Vertex, TexCoords));

		// attrib texture
		glEnableVertexArrayAttrib(s_Data.QuadVA, 3);
		glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)offsetof(Vertex, TexIndex));

		auto indices = std::make_unique<uint32_t[]>(MaxIndexCount);
		//uint32_t indices[MaxIndexCount];
		uint32_t offset = 0;
		for (int i = 0; i < MaxIndexCount; i += 6) {
			indices[i + 0] = 0 + offset;
			indices[i + 0] = 0 + offset;
			indices[i + 1] = 1 + offset;
			indices[i + 2] = 2 + offset;

			indices[i + 3] = 2 + offset;
			indices[i + 4] = 3 + offset;
			indices[i + 5] = 0 + offset;

			offset += 4;
		}

		glCreateBuffers(1, &s_Data.QUadIB);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_Data.QUadIB);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, MaxIndexCount * sizeof(uint32_t), indices.get(), GL_STATIC_DRAW);

		// draw 1x1 white texture quad
		glCreateTextures(GL_TEXTURE_2D, 1, &s_Data.WhiteTexture);
		glBindTexture(GL_TEXTURE_2D, s_Data.WhiteTexture);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		uint32_t color = 0xffffffff;
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &color);
		

	}

	void RenderBatch::Shutdown() {
		glDeleteVertexArrays(1, &s_Data.QuadVA);
		glDeleteBuffers(1, &s_Data.QuadVB);
		glDeleteBuffers(1, &s_Data.QUadIB);

		delete[] s_Data.QuadBuffer;
		s_Data.QuadBuffer = nullptr;
		delete[] sampler2d;
		sampler2d = nullptr;
	}

	void RenderBatch::BeginBatch() {
		s_Data.QuadBufferPtr = s_Data.QuadBuffer;
	}
	
	void RenderBatch::EndBatch() {
		GLsizeiptr size = (uint8_t*)s_Data.QuadBufferPtr - (uint8_t*)s_Data.QuadBuffer;
		glBindBuffer(GL_ARRAY_BUFFER, s_Data.QuadVB);
		glBufferSubData(GL_ARRAY_BUFFER, 0, size, s_Data.QuadBuffer);
	}

	void RenderBatch::Flush() {
		glUseProgram(ShaderProgam);
		GLint currentTex;
		if (s_Data.TextureSlotIndex < 32) {
			s_Data.TextureSlots[s_Data.TextureSlotIndex] = FontRenderer::CharMapList[0][' '].TextureID;
			s_Data.TextureSlotIndex++;
		}
		glGetIntegerv(GL_TEXTURE_BINDING_2D, &currentTex);  // Save current active texture
		for (unsigned int i = 0; i < s_Data.TextureSlotIndex; i++) {
			glActiveTexture(GL_TEXTURE0 + i);
			glBindTexture(GL_TEXTURE_2D, s_Data.TextureSlots[i]);  // Ensure textures are properly bound
		}

		GLint texture = glGetUniformLocation(ShaderProgam, "u_Textures");
		glUniform1iv(texture, s_Data.TextureSlotIndex, sampler2d);
		glBindVertexArray(s_Data.QuadVA);
		glActiveTexture(GL_TEXTURE0 + (s_Data.TextureSlotIndex - 1));
		glBindTexture(GL_TEXTURE_2D, FontRenderer::CharMapList[0][' '].TextureID);
		glDrawElements(GL_TRIANGLES, s_Data.IndexCount, GL_UNSIGNED_INT, nullptr);

		RenderStats.DrawCount++;

		s_Data.IndexCount = 0;
		glBindTexture(GL_TEXTURE_2D, currentTex);

		// Cleanup: unbind textures and reset shader program
		for (unsigned int i = 0; i < s_Data.TextureSlotIndex; i++) {
			glActiveTexture(GL_TEXTURE0 + i);
			glBindTexture(GL_TEXTURE_2D, 0);  // Unbind the texture
		}

		glUseProgram(0);  // Unbind the shader program
		glBindVertexArray(0);  // Unbind the vertex array

	}

	
	void RenderBatch::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int tex_index) {
		if (s_Data.IndexCount >= MaxIndexCount) {
			EndBatch();
			Flush();
			BeginBatch();
		}
		float textureIndex = static_cast<float>(tex_index);
		glm::vec2 halfSize = size / 2.0f;

		// bottom left
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x - halfSize.x, position.y - halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(0.0f, 0.0f);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;

		s_Data.QuadBufferPtr++;

		// bottom right
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x + halfSize.x, position.y - halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(1.0f, 0.0f);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;

		s_Data.QuadBufferPtr++;
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x + halfSize.x, position.y + halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(1.0f, 1.0f);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;

		s_Data.QuadBufferPtr++;

		s_Data.QuadBufferPtr->Position = glm::vec3(position.x - halfSize.x, position.y + halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(0.0f, 1.0f);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;

		s_Data.QuadBufferPtr++;


		s_Data.IndexCount += 6;
	}

	void RenderBatch::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int tex_index,
		float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3) {
		if (s_Data.IndexCount >= MaxIndexCount) {
			EndBatch();
			Flush();
			BeginBatch();
		}
		float textureIndex = static_cast<float>(tex_index);
		glm::vec2 halfSize = size / 2.0f;

		// Bottom-left
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x - halfSize.x, position.y - halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(x2, y2);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;
		s_Data.QuadBufferPtr++;

		// Bottom-right
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x + halfSize.x, position.y - halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(x3, y3);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;
		s_Data.QuadBufferPtr++;

		// Top-right
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x + halfSize.x, position.y + halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(x1, y1);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;
		s_Data.QuadBufferPtr++;

		// Top-left
		s_Data.QuadBufferPtr->Position = glm::vec3(position.x - halfSize.x, position.y + halfSize.y, 0.0f);
		s_Data.QuadBufferPtr->Color = color;
		s_Data.QuadBufferPtr->TexCoords = glm::vec2(x0, y0);
		s_Data.QuadBufferPtr->TexIndex = textureIndex;
		s_Data.QuadBufferPtr++;

		s_Data.IndexCount += 6;
	}

	void RenderBatch::DrawString(const std::string& text, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int tex_index, const glm::mat4& vp, const glm::mat4 model) {

		    std::cout << "Checking Font Texture ID: " << FontRenderer::CharMapList[0][' '].TextureID << std::endl;



		float textLength{};
		char prevChar = ' ';
		for (char c : text) {
			Character ch = FontRenderer::CharMapList[0][c];
			FT_Vector kerning = { 0, 0 };
			//if (prevChar != ' ' && (FontRenderer::faceList[0]->face_flags & FT_FACE_FLAG_KERNING)) {
			//	FT_UInt prevGlyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0], prevChar);
			//	FT_UInt glyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0], c);
			//	FT_Get_Kerning(FontRenderer::faceList[0], prevGlyphIndex, glyphIndex, FT_KERNING_DEFAULT, &kerning);
			//}
			textLength += (ch.Advance >> 6) + static_cast<float>(kerning.x >> 6);
			//if (!(FontRenderer::faceList[0]->face_flags & FT_FACE_FLAG_KERNING)) {
			//	std::cout << "Kerning not supported in this font!" << std::endl;
			//}

			//if (prevChar == 'f' || prevChar == 'd') {
			//	std::cout << "Letter: " << prevChar << std::endl;
			//	std::cout << "Kerning x: " << static_cast<float>(kerning.x >> 6) << std::endl;
			//}

			prevChar = c;
		}

		prevChar = ' ';
		float startX = position.x;
		float startY = position.y;
		
		glm::vec2 objSize{};

		for (char c : text)
		{
			if (s_Data.IndexCount >= MaxIndexCount) {
				EndBatch();
				Flush();
				BeginBatch();
			}
			FT_Vector kerning = { 0, 0 };


			Character ch = FontRenderer::CharMapList[0][c];

			float xpos = startX;
			if (prevChar == 'i' ) {
				if (c == 'l') {
					xpos; // Adjust this value as needed for more spacing
				}
			}
			else if (c == 'l') {
				xpos -= 0.01f;
			}
			if (prevChar == 'm') {
				if (c == 'i') {
					xpos -= 0.025f; // Adjust this value as needed for more spacing
				}
			}
			if (prevChar == 'l') {
				xpos += 0.008f; // Adjust this value as needed for more spacing
			}
			if (prevChar == ' ') {
				if (c == 'm') {
					xpos += 0.015f; // fixed make space
				}
			}
			if (c == 'o') {
				xpos += 0.005f; // fixed 'o' spacing
			}
			if (prevChar == 'n') {
				if (c == 'o') {
					xpos -= 0.005f; // fixed ''no''aNOther' spacing
				}
			}
			if (prevChar == 'o') {
				if (c == 't') {
					xpos -= 0.005f; // fixed 'to' spacing
				}
			}
			if (c == 'r') {
				xpos -= 0.008; // hard fix 'r' spacing kerneling
			}
			if (prevChar == 'r') {
				if (c == 'i') {
					xpos -= 0.01f; // hard fix 'grid' spacing kerneling
				}
			}
			if (prevChar == 'e') {
				if (c == 'm') {
					xpos += 0.008f; // hard fix 'empty' spacing kerneling
				}
			}
			if (prevChar == 'p') {
				if (c == 't') {
					xpos -= 0.005f; // hard fix 'empty' spacing kerneling
				}
			}
			if (prevChar == 'M') {
				if (c == 'o') {
					xpos -= 0.005f;
				}
			}
			if (prevChar == 'x') {
				if (c == 'i') {
					xpos -= 0.01f;
				}
			}
			if (prevChar == 't') {
				if (c == 'i') {
					xpos -= 0.005;
				}
			}
			//if (c == 'l') {
			//	xpos -= 0.005f; // hard fix 'l' spacing kerneling
			//}
			float ypos = startY;
			float baselineOffset = (ch.Size.y / 2);
			float advanceInPixels{};

			//if (prevChar != ' '){
			//	FT_UInt prevGlyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0], prevChar);
			//	FT_UInt glyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0], c);
			//	FT_Vector kerning;
			//	FT_Get_Kerning(FontRenderer::faceList[0], prevGlyphIndex, glyphIndex, FT_KERNING_DEFAULT, &kerning);
			//}
			advanceInPixels = (ch.Advance >> 6) + static_cast<float>(kerning.x >> 6);

			glm::vec4 pos3D = glm::vec4(xpos + (ch.Bearing.x / textLength), static_cast<float>((-ch.Bearing.y) + baselineOffset) / static_cast<float>(FontRenderer::GetLineHeight()), 0.0f, 1.0f);
			glm::vec4 scale3D = glm::vec4(ch.Size.x / textLength, static_cast<float>(ch.Size.y)/ static_cast<float>(FontRenderer::GetLineHeight()), 0.0f, 0.0f);
			glm::vec4 advance3D = glm::vec4(advanceInPixels / textLength, 0.0f, 0.0f, 0.0f);

			glm::vec4 finalPos = vp * model * pos3D;
			glm::vec4 finalScale = vp * model * scale3D;
			glm::vec4 finalAdvance = vp * model * advance3D;

			//std::cout << "finalPosV4: " << finalPos.x << " " << finalPos.y << " " << finalPos.z << " " << finalPos.w << std::endl;
			DrawQuad(glm::vec2(finalPos.x, finalPos.y), glm::vec2(finalScale.x, finalScale.y),
				color,  
				tex_index,
				ch.TexCoordX1, ch.TexCoordY2, ch.TexCoordX2, ch.TexCoordY2,
				ch.TexCoordX1, ch.TexCoordY1, ch.TexCoordX2, ch.TexCoordY1);
			
			startX += advanceInPixels / textLength;
			prevChar = c;
		}
	}
}

