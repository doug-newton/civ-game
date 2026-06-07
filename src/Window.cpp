#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

Window::Window(const char *title, int width, int height)
	:
		window(nullptr),
		listener(nullptr)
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

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glViewport(0, 0, width, height);

	glfwSetWindowUserPointer(window, this);

	glfwSetKeyCallback(window, Window::staticKeyCallback);
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::setListener(IWindowListener *listener) {
	this->listener = listener;
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(window);
}

void Window::pollEvents() {
	glfwPollEvents();
}

void Window::clearBuffers() {
	glClear(GL_COLOR_BUFFER_BIT);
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
	if (listener != nullptr) {
		listener->keyCallback(key, scanCode, action, mods);
	}
}
