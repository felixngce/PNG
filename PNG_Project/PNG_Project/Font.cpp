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
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // Disable byte-alignment restriction

        for (unsigned char c = 32; c < 128; c++) // Load ASCII Characters
        {
            if (FT_Load_Char(face, c, FT_LOAD_RENDER))
            {
                std::cerr << "ERROR::FREETYPE: Failed to load Glyph for character " << c << std::endl;
                continue;
            }

            // Generating texture for each character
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

            // Texture options
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            // Store character and its properties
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

    GLuint FontRenderer::DrawText(const std::string& word, int fontSize, const glm::vec4 color) {
        int width = 0;
        int height = 0;

        for (char c : word) {
            Character ch = CharMapList[0][c];
            width += (ch.Advance >> 6); // add advance (shift right by 6 to convert to pixel)
            height = std::max(height, ch.Size.y); // use max character height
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
        glViewport(0, 0, width, height);
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // Transparent background
        glClear(GL_COLOR_BUFFER_BIT);

        // Render each character to the framebuffer
        float x = 0;
        for (char c : word) {
            Character ch = CharMapList[0][c];

            float xpos = x + ch.Bearing.x;
            float ypos = height - ch.Bearing.y;

            float w = ch.Size.x;
            float h = ch.Size.y;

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
        GLuint wordTexture = FontRenderer::DrawText(text, 50, color); // Example font size and color

        // Bind texture to a slot in the texture array
        int textureIndex = 1;  // Assume this slot is available and set up in the shader (e.g., slot 1 for the text)
        glBindTextureUnit(textureIndex, wordTexture);

        // Call DrawQuad with the text's texture index
        RenderBatch::DrawQuad(position, size, color, textureIndex);
    }

}