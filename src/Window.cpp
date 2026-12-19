#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

Window::Window(const char *title, int width, int height)
	:
		glfwWindow(nullptr),
		initialWidth(width),
		initialHeight(height)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	glfwWindow = glfwCreateWindow(width, height, title, nullptr, nullptr);

	if (glfwWindow == nullptr) {
		throw std::runtime_error("GLFWwindow creation failed");
	}

	glfwMakeContextCurrent(glfwWindow);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("GLAD initialisation failed");
	}

	setViewportToFramebufferSize();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

Window::~Window() {
	glfwDestroyWindow(glfwWindow);
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(glfwWindow);
}

void Window::clearBuffers() {
	glClear(GL_COLOR_BUFFER_BIT);
}

void Window::swapBuffers() {
	glfwSwapBuffers(glfwWindow);
}

void Window::setShouldClose(bool flag) {
	glfwSetWindowShouldClose(glfwWindow, flag);
}

void Window::onResize() {
	setViewportToFramebufferSize();
}

void Window::setViewportToFramebufferSize() {
	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(glfwWindow, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);
}

void Window::initPoller(InputPoller *poller) {
	poller->init(glfwWindow, initialWidth, initialHeight);
}
