#include "GLFWInstance.h"

GLFWInstance::GLFWInstance() {
	if (!glfwInit()) {
		throw std::runtime_error("GLFW initialisation failed\n");
	}
}

GLFWInstance::~GLFWInstance() {
	glfwTerminate();
}
