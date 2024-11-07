#pragma once
#include "GraphicsInclude.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>
#include <string>
#include <iostream>
#include "RenderBatch.h"

namespace png {
	struct Character {
		GLuint TextureID;       // Texture ID of the glyph atlas (not needed if the atlas is handled separately)
		glm::ivec2 Size;        // Size of the glyph in pixels
		glm::ivec2 Bearing;     // Offset from baseline to left/top of the glyph
		GLuint Advance;         // Horizontal offset to advance to the next glyph
		float TexCoordX1;       // Texture coordinate for the top-left x
		float TexCoordY1;       // Texture coordinate for the top-left y
		float TexCoordX2;       // Texture coordinate for the bottom-right x
		float TexCoordY2;       // Texture coordinate for the bottom-right y
	};

	struct TexCoord
	{
		float x0, x1, x2, x3;
		float y0, y1, y2, y3;
	};

	class FontRenderer {
	public:

		static void Init();
		static void Exit();
		static bool LoadFont(const std::string& fontPath, int fontSize, int texture_slot);
	
		static void SetupRenderData();
		static GLuint DrawText(const std::string& word, int fontSize, const glm::vec4 color);
		static void RenderTextAsQuad(const std::string& text, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color);

		static std::vector<FT_Face> faceList;
		static FT_Library ft;
		static std::vector<std::map<char, Character>> CharMapList;
		static GLuint VAO, VBO;

	private:


	};
}