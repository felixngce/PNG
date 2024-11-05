#include "Font.h"

namespace png {
    FT_Library FontRenderer::ft;
    std::vector<FT_Face> FontRenderer::faceList;
    std::vector<std::map<char, Character>> FontRenderer::CharMapList;
    GLuint FontRenderer::VAO;
    GLuint FontRenderer::VBO;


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


    bool FontRenderer::LoadFont(const std::string& fontPath, int fontSize)
    {
        FT_Face face;
        std::map<GLchar, Character> charmap;


        FT_Error error = FT_New_Face(ft, fontPath.c_str(), 0, &face);
        if (error)
        {
            std::cout << "Failed to load font: " << fontPath << " error code: " << error << std::endl;
            return false;
        }

        FT_Set_Pixel_Sizes(face, 0, fontSize);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        for (unsigned char c = 32; c < 128; c++)
        {
            if (FT_Load_Char(face, c, FT_LOAD_RENDER))
            {
                std::cerr << "ERROR::FREETYPE: Failed to load Glyph for character " << c << std::endl;
                continue;
            }

            GLuint texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);
            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RED,
                face->glyph->bitmap.width,
                face->glyph->bitmap.rows,
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                face->glyph->bitmap.buffer);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            Character character = {
                texture,
                glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
                glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
                face->glyph->advance.x};
            charmap[c] = character;
        }
    
        faceList.push_back(face);
        CharMapList.push_back(charmap);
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

}