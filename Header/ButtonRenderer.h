#pragma once
#include "Renderer.h"
#include <string>
#include "Button.h"

#define NUM_SLICES 40

class ButtonRenderer : public Renderer {
public:
    ButtonRenderer();
    ~ButtonRenderer();

    void setup() override;
    void drawButton(const Button& btn);

private:
    void generateCircleVertices(float* vertices, const Button& btn);
    void generateCircleOutlineVertices(float* vertices, const Button& btn, float outlineWidth);
};