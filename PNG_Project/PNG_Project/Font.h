/* Start Header
*****************************************************************/
/*!
\file Font.h
\author Peh Jun Wei Gabriel, 2301454, peh.j
\par peh.j@digipen.edu
\date November 8, 2024
\brief This file contains the declarations for the FontRenderer class,
	   which handles font loading, character texture management, and text rendering.

The FontRenderer class is designed to load fonts using FreeType, generate texture
atlases for characters, and render text as quads using OpenGL. It provides methods
to initialize and clean up FreeType, load font files, create glyph texture coordinates,
and render strings onto the screen or off-screen textures. Additionally, it maintains
a collection of loaded fonts and character maps.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
*/
/* End Header
*****************************************************************/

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
		static GLuint DrawText(const std::string& word, float x, float y, int fontSize, const glm::vec4 color);
		static void RenderTextAsQuad(const std::string& text, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color);
		static void ClearCache();
		static bool ReloadFont(const std::string& fontPath, int fontSize, int textureSize);
		static int GetLineHeight() { return lineHeight; }
		static std::vector<FT_Face> faceList;
		static FT_Library ft;
		static std::vector<std::map<char, Character>> CharMapList;
		static GLuint VAO, VBO;

	private:
		// Cache for pre-rendered glyphs
		static std::unordered_map<char, Character> glyphCache;

		// OpenGL texture ID for the glyph atlas
		static unsigned int textureAtlasID;

		// Font-specific metrics
		static int lineHeight;
		static int ascent;
		static int descent;

	};

}

