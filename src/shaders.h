#ifndef SHADERS_H
#define SHADERS_H

#include "glad.h"
#include <GLFW/glfw3.h>
#include <stdexcept>
#include <sstream>
#include <string>

#include "files.h"

//	creation of a shader program
GLuint createProgram(const std::string& name) noexcept(false);

//	compilation of vertex or fragment shaders
GLuint compileShader(GLenum type, const GLchar* source) noexcept(false);

//	linking of shaders together into a program
void linkProgram(GLuint shaderProgramID) noexcept(false);

#endif
