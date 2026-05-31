#include "gl_init.h"

void initGLFW() noexcept(false) {
	if (!glfwInit()) {
		std::stringstream error;
		error << "GLFW initialisation failed\n";
		throw std::runtime_error(error.str());
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
}

GLFWwindow* createWindow(const char* title, int width, int height) noexcept(false) {
	GLFWwindow* window = nullptr;

	window = glfwCreateWindow(width, height, title, nullptr, nullptr);

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::stringstream error;
		error << "GLAD initialisation failed";
		throw std::runtime_error(error.str());
	}

	glViewport(0, 0, width, height);

	return window;
}

