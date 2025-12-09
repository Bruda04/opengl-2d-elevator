#include "../Header/TextureRenderer.h"
#include <GL/glew.h>

TextureRenderer::TextureRenderer() {}

TextureRenderer::~TextureRenderer() {}

void TextureRenderer::setup() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Buffer for quad: 4 vertices * 4 attributes (x, y, u, v)
    glBufferData(GL_ARRAY_BUFFER, 4 * 4 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    // Position attribute (x, y)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Texture coordinate attribute (u, v)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void TextureRenderer::drawTexture(unsigned int textureID, float x, float y, float width, float height, float alpha, bool mirror) {
    // Create quad vertices with texture coordinates
    // Standard texture coordinates: (0,0) bottom-left, (1,1) top-right
    float vertices[] = {
        // x, y, u, v
        x,         y,          0.0f, 0.0f,  // bottom-left
        x + width, y,          1.0f, 0.0f,  // bottom-right
        x + width, y + height, 1.0f, 1.0f,  // top-right
        x,         y + height, 0.0f, 1.0f   // top-left
    };

	vertices[2] = mirror ? 1.0f : 0.0f;               // bottom-left u
	vertices[6] = mirror ? 0.0f : 1.0f;               // bottom-right u
	vertices[10] = mirror ? 0.0f : 1.0f;              // top-right u
	vertices[14] = mirror ? 1.0f : 0.0f;              // top-left u


    glUseProgram(shaderProgram);

    // Set alpha uniform
    glUniform1f(glGetUniformLocation(shaderProgram, "alpha"), alpha);

    // Bind texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler"), 0);

    // Draw quad
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}