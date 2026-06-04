#include "gl_init.h"

void initGLFW() noexcept(false) {
	if (!glfwInit()) {
		throw std::runtime_error("GLFW initialisation failed\n");
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
}

GLFWwindow* createWindow(const char* title, int width, int height) noexcept(false) {
	GLFWwindow* window = nullptr;

	window = glfwCreateWindow(width, height, title, nullptr, nullptr);

	if (window == nullptr) {
		throw std::runtime_error("GLFWwindow creation failed");
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("GLAD initialisation failed");
	}

	glViewport(0, 0, width, height);

	return window;
}

