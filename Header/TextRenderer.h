#pragma once

#include "Renderer.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>
#include <string>

struct Character {
    unsigned int textureID;
    int sizeX, sizeY;
    int bearingX, bearingY;
    unsigned int advance;
};

class TextRenderer : public Renderer {
private:
    std::map<char, Character> characters;
    FT_Library ft;
    FT_Face face;

public:
    TextRenderer();
    ~TextRenderer();

    bool initialize(const char* fontPath, unsigned int fontSize);
    void setup() override;
    void renderText(std::string text, float x, float y, float scale, int screenWidth, int screenHeight);
};