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
		GLuint TextureID;   // Texture ID for the glyph
		glm::ivec2 Size;    // Size of the glyph
		glm::ivec2 Bearing; // Offset from baseline to left/top of the glyph
		GLuint Advance;     // Horizontal offset to advance to next glyph
	};

	class FontRenderer {
	public:

		static void Init();
		static void Exit();
		static bool LoadFont(const std::string& fontPath, int fontSize);
	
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