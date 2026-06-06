#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

Window::Window(const char *title, int width, int height)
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

	glfwSetKeyCallback(window, Window::staticKeyCallback);
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::setContextHandler(IContextHandler *handler) {
	this->handler = handler;
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(window);
}

void Window::pollEvents() {
	glfwPollEvents();
}

void Window::swapBuffers() {
	glfwSwapBuffers(window);
}

void Window::setShouldClose(bool flag) {
	glfwSetWindowShouldClose(window, flag);
}

void Window::staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods) {
	Window *windowContext = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowContext != nullptr) {
		windowContext->keyCallback(key, scanCode, action, mods);
	}
}

void Window::keyCallback(int key, int scanCode, int action, int mods) {
	if (handler != nullptr) {
		handler->keyCallback(key, scanCode, action, mods);
	}
}
