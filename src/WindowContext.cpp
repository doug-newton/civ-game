#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

#include "WindowContext.h"

WindowContext::WindowContext(const char *title, int width, int height)
	:
		window(nullptr),
		handler(nullptr)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	window = glfwCreateWindow(width, height, title, nullptr, nullptr);

	if (window == nullptr) {
		throw std::runtime_error("GLFWwindow creation failed");
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("GLAD initialisation failed");
	}

	glViewport(0, 0, width, height);

	glfwSetWindowUserPointer(window, this);

	glfwSetKeyCallback(window, WindowContext::staticKeyCallback);
}

WindowContext::~WindowContext() {
	glfwDestroyWindow(window);
}

void WindowContext::setContextHandler(IContextHandler *handler) {
	this->handler = handler;
}

bool WindowContext::shouldClose() {
	return glfwWindowShouldClose(window);
}

void WindowContext::pollEvents() {
	glfwPollEvents();
}

void WindowContext::swapBuffers() {
	glfwSwapBuffers(window);
}

void WindowContext::setShouldClose(bool flag) {
	glfwSetWindowShouldClose(window, flag);
}

void WindowContext::staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods) {
	WindowContext *windowContext = static_cast<WindowContext*>(glfwGetWindowUserPointer(window));

	if (windowContext != nullptr) {
		windowContext->keyCallback(key, scanCode, action, mods);
	}
}

void WindowContext::keyCallback(int key, int scanCode, int action, int mods) {
	if (handler != nullptr) {
		handler->keyCallback(key, scanCode, action, mods);
	}
}
