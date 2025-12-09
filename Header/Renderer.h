#pragma once

#include <GL/glew.h>

class Renderer {
protected:
    unsigned int VAO, VBO;
    unsigned int shaderProgram;

public:
    Renderer();
    virtual ~Renderer();

    virtual void setup() = 0;

    void setShader(unsigned int shader);
    unsigned int getShader() const;
};