/* Start Header
*****************************************************************/
/*!
\file Font.cpp
\author Peh Jun Wei Gabriel, 2301454, peh.j
\par peh.j@digipen.edu
\date November 8, 2024
\brief This file implements the FontRenderer class for loading, rendering,
       and managing fonts using FreeType, and drawing text with OpenGL.

The FontRenderer class is responsible for initializing FreeType, loading font
files, generating texture atlases for characters, and rendering text using
OpenGL. It provides methods to draw individual characters or entire strings
as quads on the screen, utilizing texture atlases for efficient rendering.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
*/
/* End Header
*****************************************************************/

// file headers
#include "Font.h"
#include <algorithm>


namespace png {
    FT_Library FontRenderer::ft;
    std::vector<FT_Face> FontRenderer::faceList;
    std::vector<std::map<char, Character>> FontRenderer::CharMapList;
    GLuint FontRenderer::VAO;
    GLuint FontRenderer::VBO;

    std::unordered_map<char, Character> FontRenderer::glyphCache;
    unsigned int FontRenderer::textureAtlasID = 0;
    int FontRenderer::lineHeight = 0;
    int FontRenderer::ascent = 0;
    int FontRenderer::descent = 0;



    void FontRenderer::Init()
    {
        if (FT_Init_FreeType(&ft))
        {
            std::cout << "ERROR::FREETYPE: Could not initialize FreeType Library" << std::endl;
            throw std::runtime_error("Failed to initialize FreeType Library");
        }
    }

    void FontRenderer::Exit()
    {
        for (auto& face : faceList)
        {
            // free face x;
            FT_Done_Face(face);
        }
        FT_Done_FreeType(ft);
    }


#include <ft2build.h>
#include FT_FREETYPE_H



    bool FontRenderer::LoadFont(const std::string& fontPath, int fontSize, int texture_slot) {
        // Initialize FreeType library
        FT_Library ftLibrary;
        if (FT_Init_FreeType(&ftLibrary)) {
            std::cerr << "ERROR: Could not initialize FreeType Library" << std::endl;
            return false;
        }

        // Load the font face
        FT_Face face;
        if (FT_New_Face(ftLibrary, fontPath.c_str(), 0, &face)) {
            std::cerr << "ERROR: Failed to load font: " << fontPath << std::endl;
            FT_Done_FreeType(ftLibrary);
            return false;
        }

        // Set the font size
        FT_Set_Pixel_Sizes(face, 0, fontSize);

		if (FT_HAS_KERNING(face)) {
			std::cout << "Font has kerning" << std::endl;
		}
		else {
			std::cout << "Font does not have kerning" << std::endl;
		}

        FontRenderer::ascent = face->ascender >> 6;
        FontRenderer::descent = abs(face->descender >> 6);
        FontRenderer::lineHeight = (face->height >> 6);


        // Create a texture atlas
        GLuint textureAtlas;
        glGenTextures(1, &textureAtlas);
        glActiveTexture(GL_TEXTURE0 + texture_slot);
        glBindTexture(GL_TEXTURE_2D, textureAtlas);

        // Set texture parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Allocate space for the texture atlas (assuming a maximum size of 1024x1024 pixels)
        int atlasWidth = 1024;
        int atlasHeight = 1024;
        std::vector<unsigned char> atlasData(atlasWidth * atlasHeight, 0);

        int xOffset = 0;
        int yOffset = 0;
        int rowHeight = 0;
        std::map<char, Character> characters;

        for (unsigned char c = 32; c < 127; ++c) {
            // Load the character glyph
            if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
                std::cerr << "ERROR: Failed to load glyph for character: " << c << std::endl;
                continue;
            }

            // Ensure rowHeight includes descenders
            rowHeight = std::max(
                static_cast<int>(rowHeight),
                static_cast<int>(face->glyph->bitmap.rows)
            );

            // Check if we need to move to the next row
            if (static_cast<unsigned int>(xOffset) + static_cast<unsigned int>(face->glyph->bitmap.width) >= static_cast<unsigned int>(atlasWidth)) {
                xOffset = 0;
                yOffset += rowHeight;
                rowHeight = 0;
            }

            // Update the row height
            rowHeight = (rowHeight > static_cast<int>(face->glyph->bitmap.rows)) ? rowHeight : face->glyph->bitmap.rows;

            // Copy the glyph bitmap data into the texture atlas
            for (int y = 0; y < static_cast<int>(face->glyph->bitmap.rows); ++y) {
                for (int x = 0; x < static_cast<int>(face->glyph->bitmap.width); ++x) {
                    atlasData[(yOffset + y) * atlasWidth + (xOffset + x)] = face->glyph->bitmap.buffer[y * face->glyph->bitmap.width + x];
                }
            }

            // Calculate texture coordinates for the character
            float texCoordX1 = static_cast<float>(xOffset) / atlasWidth;
            float texCoordY1 = static_cast<float>(yOffset) / atlasHeight;
            float texCoordX2 = static_cast<float>(xOffset + face->glyph->bitmap.width) / atlasWidth;
            float texCoordY2 = static_cast<float>(yOffset + face->glyph->bitmap.rows) / atlasHeight;

            // Create a Character structure and store it
            Character character = {
                textureAtlas,
                glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
                glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
                static_cast<GLuint>(face->glyph->advance.x),
                texCoordX1,
                texCoordY1,
                texCoordX2,
                texCoordY2
            };
            characters[c] = character;

            // Move to the next position in the atlas
            xOffset += face->glyph->bitmap.width;

            
        }
        faceList.push_back(face);

        // Upload the texture atlas data to OpenGL
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, atlasWidth, atlasHeight, 0, GL_RED, GL_UNSIGNED_BYTE, atlasData.data());

        CharMapList.push_back(characters);
        if (!CharMapList.empty()) {
            for (auto& pair : CharMapList[0]) {
                pair.second.TextureID = textureAtlas;
                
            }
            std::cout << "THIS IS CHAR MAP LIST: " << CharMapList[0][0].TextureID << std::endl;
            //std::cout << "Assigned Texture ID: " << textureAtlas << " to all characters in CharMapList[0]" << std::endl;
        }
        glBindTextureUnit(texture_slot, textureAtlas);
        // Clean up
        //FT_Done_Face(face);
        //FT_Done_FreeType(ftLibrary);

        return true;
    }

    // Implementation of ClearCache
    void FontRenderer::ClearCache() {
        // Step 1: Clear the glyph cache
        glyphCache.clear();

        // Step 2: Delete the texture atlas if it exists
        if (textureAtlasID != 0) {
            glDeleteTextures(1, &textureAtlasID);
            textureAtlasID = 0;
        }

        // Step 3: Clear character maps
        CharMapList.clear();
        faceList.clear();

        // Step 4: Reset font metrics
        lineHeight = 0;
        ascent = 0;
        descent = 0;
    }


    bool FontRenderer::ReloadFont(const std::string& fontPath, int fontSize, int textureSlot) {
        // Step 1: Clear the existing cache before loading a new font
        ClearCache();

        // Step 2: Load the new font
        bool success = LoadFont(fontPath, fontSize, textureSlot);
        if (!success) {
            return false;
        }
        return true;
    }



    void FontRenderer::SetupRenderData()
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    GLuint FontRenderer::DrawText(const std::string& word, float x, float y, int fontSize, const glm::vec4 color) {
        int width = 0;
        int height = 0;
        (void) fontSize;
        (void)color;

        for (char c : word) {
            Character ch = CharMapList[0][c];
            width += (ch.Advance >> 6); // add advance (shift right by 6 to convert to pixel)
            height = std::max(height, ch.Size.y - ch.Bearing.y); // use max character height
        }

        // create an off-screen frame buffer
        GLuint fbo;
        glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);

        // Create texture to store the word
        GLuint wordTexture;
        glGenTextures(1, &wordTexture);
        glBindTexture(GL_TEXTURE_2D, wordTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, wordTexture, 0);

        // Set viewport to the texture size
        //glViewport(0, 0, width, height);
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // Transparent background
        glClear(GL_COLOR_BUFFER_BIT);

        for (char c : word) {
            Character ch = CharMapList[0][c];

            float xpos = x + ch.Bearing.x;
            float ypos = y + (ch.Size.y - ch.Bearing.y);

            float w = static_cast<float>(ch.Size.x);
            float h = static_cast<float>(ch.Size.y);

            // Set up a quad for each character
            float vertices[6][4] = {
                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos,     ypos,       0.0f, 1.0f },
                { xpos + w, ypos,       1.0f, 1.0f },

                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos + w, ypos,       1.0f, 1.0f },
                { xpos + w, ypos + h,   1.0f, 0.0f }
            };

            // Bind character texture
            glBindTexture(GL_TEXTURE_2D, ch.TextureID);

            // Render character quad
            glBindBuffer(GL_ARRAY_BUFFER, RenderBatch::s_Data.QuadVB);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
            glDrawArrays(GL_TRIANGLES, 0, 6);

            // Move cursor to the next position
            x += (ch.Advance >> 6);
        }

        // Restore previous framebuffer and viewport
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        glDeleteFramebuffers(1, &fbo);

        return wordTexture; // Return the texture ID containing the whole word
    }

    void FontRenderer::RenderTextAsQuad(const std::string& text, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) {
        // Generate texture for the text
        GLuint wordTexture = FontRenderer::DrawText(text, position.x, position.y, 50, color); // Example font size and color

        // Bind texture to a slot in the texture array
        int textureIndex = 1;  // Assume this slot is available and set up in the shader (e.g., slot 1 for the text)
        glBindTextureUnit(textureIndex, wordTexture);

        // Call DrawQuad with the text's texture index
        RenderBatch::DrawQuad(position, size, color, textureIndex);
    }

}
