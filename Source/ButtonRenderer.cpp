#include "../Header/ButtonRenderer.h"
#include <cmath>
#include <algorithm>

#define M_PI 3.14159265358979323846

ButtonRenderer::ButtonRenderer() {}

ButtonRenderer::~ButtonRenderer() {}

void ButtonRenderer::setup() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    size_t bufferSize = std::max((NUM_SLICES + 2) * 6, (NUM_SLICES + 1) * 12) * sizeof(float);
    glBufferData(GL_ARRAY_BUFFER, bufferSize, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void ButtonRenderer::generateCircleVertices(float* vertices, const Button& btn) {
    float r = 0.3f, g = 0.3f, b = 0.3f;
    if (btn.isPressed) {
        r = 0.1f; g = 0.7f; b = 0.3f;
    }

    vertices[0] = btn.x;
    vertices[1] = btn.y;
    vertices[2] = r;
    vertices[3] = g;
    vertices[4] = b;
    vertices[5] = 1.0f;

    for (int i = 1; i < NUM_SLICES + 2; ++i) {
        float angle = (i - 1) * 2 * M_PI / NUM_SLICES;
        vertices[i * 6] = cos(angle) * btn.radius + btn.x;
        vertices[i * 6 + 1] = sin(angle) * btn.radius + btn.y;
        vertices[i * 6 + 2] = r;
        vertices[i * 6 + 3] = g;
        vertices[i * 6 + 4] = b;
        vertices[i * 6 + 5] = 1.0f;
    }
}

void ButtonRenderer::generateCircleOutlineVertices(float* vertices, const Button& btn, float outlineWidth) {
    float r = 1.0f, g = 1.0f, b = 1.0f;

    for (int i = 0; i < NUM_SLICES + 1; ++i) {
        float angle = i * 2 * M_PI / NUM_SLICES;

        vertices[i * 12] = cos(angle) * btn.radius + btn.x;
        vertices[i * 12 + 1] = sin(angle) * btn.radius + btn.y;
        vertices[i * 12 + 2] = r;
        vertices[i * 12 + 3] = g;
        vertices[i * 12 + 4] = b;
        vertices[i * 12 + 5] = 1.0f;

        vertices[i * 12 + 6] = cos(angle) * (btn.radius + outlineWidth) + btn.x;
        vertices[i * 12 + 7] = sin(angle) * (btn.radius + outlineWidth) + btn.y;
        vertices[i * 12 + 8] = r;
        vertices[i * 12 + 9] = g;
        vertices[i * 12 + 10] = b;
        vertices[i * 12 + 11] = 1.0f;
    }
}



void ButtonRenderer::drawButton(const Button& btn) {
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    if (btn.isPressed) {
        float outlineVertices[(NUM_SLICES + 1) * 12];
        generateCircleOutlineVertices(outlineVertices, btn, 0.005f);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(outlineVertices), outlineVertices);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, (NUM_SLICES + 1) * 2);
    }

    float verticesCirc[(NUM_SLICES + 2) * 6];
    generateCircleVertices(verticesCirc, btn);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verticesCirc), verticesCirc);
    glDrawArrays(GL_TRIANGLE_FAN, 0, NUM_SLICES + 2);
}