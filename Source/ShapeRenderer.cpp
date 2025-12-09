#include "../Header/ShapeRenderer.h"

ShapeRenderer::ShapeRenderer() {}

ShapeRenderer::~ShapeRenderer() {}

void ShapeRenderer::setup() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Buffer for quad vertices (4 vertices * 6 attributes: x, y, r, g, b, a)
    glBufferData(GL_ARRAY_BUFFER, 4 * 6 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void ShapeRenderer::drawRectangle(float x, float y, float width, float height, float r, float g, float b, float a) {
    float vertices[] = {
        // x, y, r, g, b, a
        x, y, r, g, b, a,
        x + width, y, r, g, b, a,
        x + width, y + height, r, g, b, a,
        x, y + height, r, g, b, a
    };

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}


void ShapeRenderer::drawLine(float x1, float y1, float x2, float y2) {
    float lineVertices[] = {
        x1, y1, 1.0f, 1.0f, 1.0f, 1.0f,
        x2, y2, 1.0f, 1.0f, 1.0f, 1.0f
    };

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(lineVertices), lineVertices);
    glDrawArrays(GL_LINES, 0, 2);
}