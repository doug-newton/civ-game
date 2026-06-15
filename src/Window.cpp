#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"
#include "InputRelay.h"

Window::Window(const char *title, int width, int height)
	:
		window(nullptr)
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

	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(window, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	glfwSetWindowUserPointer(window, this);

	glfwSetWindowSizeCallback(window, Window::staticWindowSizeCallback);
	glfwSetKeyCallback(window, Window::staticKeyCallback);
	glfwSetMouseButtonCallback(window, Window::staticMouseButtonCallback);
	glfwSetScrollCallback(window, Window::staticScrollCallback);
	glfwSetCursorPosCallback(window, Window::staticCursorPosCallback);

	InputRelay::registerSource(this);
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::onListenerChanged() {
	int width, height;
	glfwGetWindowSize(window, &width, &height);

	float width_f = static_cast<float>(width);
	float height_f = static_cast<float>(height);
	InputRelay::windowSizeCallback(width_f, height_f);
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

void Window::staticWindowSizeCallback(GLFWwindow *window, int width, int height) {
	Window *windowInstance = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowInstance != nullptr) {
		windowInstance->windowSizeCallback(width, height);
	}
}

void Window::staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods) {
	Window *windowInstance = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowInstance != nullptr) {
		windowInstance->keyCallback(key, scanCode, action, mods);
	}
}

void Window::staticMouseButtonCallback(GLFWwindow *window, int button, int action, int mods) {
	Window *windowInstance = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowInstance != nullptr) {
		windowInstance->mouseButtonCallback(button, action, mods);
	}
}

void Window::staticScrollCallback(GLFWwindow *window, double xOffset, double yOffset) {
	Window *windowInstance = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowInstance != nullptr) {
		windowInstance->scrollCallback(xOffset, yOffset);
	}
}

void Window::staticCursorPosCallback(GLFWwindow *window, double x, double y) {
	Window *windowInstance = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (windowInstance != nullptr) {
		windowInstance->cursorPosCallback(x, y);
	}
}

void Window::windowSizeCallback(int width, int height) {
	float width_f = static_cast<float>(width);
	float height_f = static_cast<float>(height);

	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(window, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);

	InputRelay::windowSizeCallback(width_f, height_f);
}

void Window::keyCallback(int key, int scanCode, int action, int mods) {
	InputRelay::keyCallback(key, scanCode, action, mods);
}

void Window::mouseButtonCallback(int button, int action, int mods) {
	//	only considering left mouse button clicks for now

	if (button != GLFW_MOUSE_BUTTON_LEFT) {
		return;
	}

	if (action != GLFW_PRESS) {
		return;
	}

	//	get cursor position
	//	e.g. [0-640], [0-480] from top left to bottom right

	double cursor_x = 0.0;
	double cursor_y = 0.0;

	glfwGetCursorPos(window, &cursor_x, &cursor_y);

	float cursor_x_f = static_cast<float>(cursor_x);
	float cursor_y_f = static_cast<float>(cursor_y);

	//	get window size
	//	e.g. 640, 480

	int window_w = 1;
	int window_h = 1;

	glfwGetWindowSize(window, &window_w, &window_h);

	float window_w_f = static_cast<float>(window_w);
	float window_h_f = static_cast<float>(window_h);

	//	invert y position
	//	e.g. [0-480] -> [480-0]
	cursor_y_f = window_h_f - cursor_y_f;

	InputRelay::clickCallback(cursor_x_f, cursor_y_f);
}

void Window::scrollCallback(double xOffset, double yOffset) {
	InputRelay::scrollCallback(xOffset, yOffset);
}

void Window::cursorPosCallback(double x, double y) {
	InputRelay::cursorPosCallback(x, y);
}
