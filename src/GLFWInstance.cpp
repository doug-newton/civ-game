#include "GLFWInstance.h"
#include "glad_and_glfw.h"
#include <stdexcept>

GLFWInstance::GLFWInstance() {
	if (!glfwInit()) {
		throw std::runtime_error("GLFW initialisation failed\n");
	}
}

GLFWInstance::~GLFWInstance() {
	glfwTerminate();
}
