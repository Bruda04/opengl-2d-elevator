#pragma once
#include "Renderer.h"

class ShapeRenderer : public Renderer {
public:
    ShapeRenderer();
    ~ShapeRenderer();

    void setup() override;

    // Basic shapes
    void drawRectangle(float x, float y, float width, float height, float r, float g, float b, float a = 1.0f);
    void drawLine(float x1, float y1, float x2, float y2);

};