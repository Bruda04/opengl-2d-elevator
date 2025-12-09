#pragma once

#include "Renderer.h"

class TextureRenderer : public Renderer {
public:
    TextureRenderer();
    ~TextureRenderer();

    void setup() override;

    // Draw textured quad with position and size in NDC coordinates
    void drawTexture(unsigned int textureID, float x, float y, float width, float height, float alpha = 1.0f, bool mirror = false);
};