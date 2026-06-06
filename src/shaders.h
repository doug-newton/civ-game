#ifndef SHADERS_H
#define SHADERS_H

#include "glad_and_glfw.h"
#include "files.h"
#include "ShaderProgram.h"
#include <stdexcept>
#include <sstream>
#include <string>

ShaderProgram createProgram(const std::string& name) noexcept(false);

GLuint compileShader(GLenum type, const GLchar* source) noexcept(false);

void linkProgram(GLuint shaderProgramID) noexcept(false);

#endif
