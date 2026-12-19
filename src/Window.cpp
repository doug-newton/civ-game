#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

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

	setViewportToFramebufferSize();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);

	glfwSetWindowUserPointer(window, this);

	glfwSetWindowSizeCallback(window, Window::staticWindowSizeCallback);
	glfwSetMouseButtonCallback(window, Window::staticMouseButtonCallback);
	glfwSetScrollCallback(window, Window::staticScrollCallback);
	glfwSetCursorPosCallback(window, Window::staticCursorPosCallback);

	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::setViewportToFramebufferSize() {
	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(window, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(window);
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

glm::vec2 Window::getSize() {
	return input.windowSize;
}

