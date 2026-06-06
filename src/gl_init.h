#ifndef GL_INIT_H
#define GL_INIT_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

GLFWwindow* createWindow(const char* title, int width, int height) noexcept(false);

#endif
