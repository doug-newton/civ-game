#include "glad_and_glfw.h"
#include <stdexcept>
#include "Window.h"

Window::Window(const char *title, int width, int height)
	:
		glfwWindowHandle(nullptr)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	glfwWindowHandle = glfwCreateWindow(width, height, title, nullptr, nullptr);

	if (glfwWindowHandle == nullptr) {
		throw std::runtime_error("GLFWwindow creation failed");
	}

	glfwMakeContextCurrent(glfwWindowHandle);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("GLAD initialisation failed");
	}

	updateViewport();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

Window::~Window() {
	glfwDestroyWindow(glfwWindowHandle);
}

void Window::pollEvents() {
	glfwPollEvents();
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(glfwWindowHandle);
}

void Window::clearBuffers() {
	glClear(GL_COLOR_BUFFER_BIT);
}

void Window::swapBuffers() {
	glfwSwapBuffers(glfwWindowHandle);
}

void Window::setShouldClose(bool flag) {
	glfwSetWindowShouldClose(glfwWindowHandle, flag);
}

glm::vec2 Window::getSize() {
	int width, height;
	glfwGetWindowSize(glfwWindowHandle, &width, &height);
	return { static_cast<float>(width), static_cast<float>(height) };
}

void Window::updateViewport() {
	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(glfwWindowHandle, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);
}
