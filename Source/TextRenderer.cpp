#include "../Header/TextRenderer.h"
#include <iostream>

TextRenderer::TextRenderer() {}

TextRenderer::~TextRenderer() {
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
}

bool TextRenderer::initialize(const char* fontPath, unsigned int fontSize) {
    if (FT_Init_FreeType(&ft)) {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return false;
    }

    if (FT_New_Face(ft, fontPath, 0, &face)) {
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
        return false;
    }

    FT_Set_Pixel_Sizes(face, 0, fontSize);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (unsigned char c = 0; c < 128; c++) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
            continue;
        }

        unsigned int texture;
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
            face->glyph->bitmap.buffer
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character = {
            texture,
            (int)face->glyph->bitmap.width,
            (int)face->glyph->bitmap.rows,
            face->glyph->bitmap_left,
            face->glyph->bitmap_top,
            (unsigned int)face->glyph->advance.x
        };
        characters.insert(std::pair<char, Character>(c, character));
    }

    return true;
}

void TextRenderer::setup() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void TextRenderer::renderText(std::string text, float x, float y, float scale, int screenWidth, int screenHeight) {
    glUseProgram(shaderProgram);
    glUniform3f(glGetUniformLocation(shaderProgram, "textColor"), 1.0f, 1.0f, 1.0f);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);

    float textWidth = 0.0f;
    for (char c : text) {
        Character ch = characters[c];
        textWidth += (ch.advance >> 6) * scale;
    }

    float xPixel = ((x + 1.0f) / 2.0f) * screenWidth;
    float yPixel = ((y + 1.0f) / 2.0f) * screenHeight;

    xPixel -= textWidth / 2.0f;
    yPixel -= 12.0f * scale;

    for (char c : text) {
        Character ch = characters[c];

        float xpos = xPixel + ch.bearingX * scale;
        float ypos = yPixel - (ch.sizeY - ch.bearingY) * scale;

        float w = ch.sizeX * scale;
        float h = ch.sizeY * scale;

        float x1 = (xpos / screenWidth) * 2.0f - 1.0f;
        float y1 = (ypos / screenHeight) * 2.0f - 1.0f;
        float x2 = ((xpos + w) / screenWidth) * 2.0f - 1.0f;
        float y2 = ((ypos + h) / screenHeight) * 2.0f - 1.0f;

        float vertices[6][4] = {
            { x1, y2, 0.0f, 0.0f },
            { x1, y1, 0.0f, 1.0f },
            { x2, y1, 1.0f, 1.0f },

            { x1, y2, 0.0f, 0.0f },
            { x2, y1, 1.0f, 1.0f },
            { x2, y2, 1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch.textureID);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        xPixel += (ch.advance >> 6) * scale;
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}