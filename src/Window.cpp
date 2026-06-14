#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

Window::Window(const char *title, int width, int height)
	:
		window(nullptr),
		inputListener(nullptr)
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

	glfwSetKeyCallback(window, Window::staticKeyCallback);
	glfwSetMouseButtonCallback(window, Window::staticMouseButtonCallback);
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::setInputListener(InputListener *inputListener) {
	this->inputListener = inputListener;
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

void Window::keyCallback(int key, int scanCode, int action, int mods) {
	if (inputListener != nullptr) {
		inputListener->keyCallback(key, scanCode, action, mods);
	}
}

void Window::mouseButtonCallback(int button, int action, int mods) {
	if (inputListener == nullptr) {
		return;
	}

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

	//	convert [0-640] -> [-1, 1]
	float normalized_x = (cursor_x_f * 2 - window_w_f) / window_w_f;
	//	convert [0-480] -> [1, -1]
	float normalized_y = (-cursor_y_f * 2 + window_h_f) / window_h_f;

	inputListener->clickCallback(normalized_x, normalized_y);
}
