#include "../Header/Renderer.h"

Renderer::Renderer() : VAO(0), VBO(0), shaderProgram(0) {}

Renderer::~Renderer() {
    if (VAO != 0) glDeleteVertexArrays(1, &VAO);
    if (VBO != 0) glDeleteBuffers(1, &VBO);
}

void Renderer::setShader(unsigned int shader) {
    shaderProgram = shader;
}

unsigned int Renderer::getShader() const {
    return shaderProgram;
}