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

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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

	//	InputRelay::windowSizeCallback(width_f, height_f);
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(window);
}

namespace {
	struct KeyMapping {
		Keyboard key;
		int glfwKey;
	};
	constexpr KeyMapping keyMappings[] = {
		{ Keyboard::ESCAPE, GLFW_KEY_ESCAPE },
		{ Keyboard::W, GLFW_KEY_W },
		{ Keyboard::A, GLFW_KEY_A },
		{ Keyboard::S, GLFW_KEY_S },
		{ Keyboard::D, GLFW_KEY_D },
		{ Keyboard::LEFT, GLFW_KEY_LEFT },
		{ Keyboard::RIGHT, GLFW_KEY_RIGHT },
		{ Keyboard::UP, GLFW_KEY_UP },
		{ Keyboard::DOWN, GLFW_KEY_DOWN }
	};
};

void Window::pollEvents() {
	glfwPollEvents();

	std::bitset<std::size_t(Keyboard::COUNT)> keyboardState;

	for (const KeyMapping& mapping: keyMappings) {
		bool down = glfwGetKey(window, mapping.glfwKey) == GLFW_PRESS;
		//	it's been pressed if not down before and down now
		bool pressed = !input.keyDown[std::size_t(mapping.key)] && down;
		//	it's been released if not down now and was down before
		bool released = !down && input.keyDown[std::size_t(mapping.key)];

		input.keyDown[std::size_t(mapping.key)] = down;
		input.keyPressed[std::size_t(mapping.key)] = pressed;
		input.keyReleased[std::size_t(mapping.key)] = released;
	}

	InputRelay::process(input);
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

	InputRelay::process(input);
	//	InputRelay::windowSizeCallback(width_f, height_f);
}

void Window::keyCallback(int key, int scanCode, int action, int mods) {
	InputRelay::process(input);
	//	InputRelay::keyCallback(key, scanCode, action, mods);
}

void Window::mouseButtonCallback(int button, int action, int mods) {
	double cursor_x = 0.0;
	double cursor_y = 0.0;

	glfwGetCursorPos(window, &cursor_x, &cursor_y);

	float cursor_x_f = static_cast<float>(cursor_x);
	float cursor_y_f = static_cast<float>(cursor_y);

	InputRelay::process(input);
	//	InputRelay::clickCallback(button, action, mods, cursor_x_f, cursor_y_f);
}

void Window::scrollCallback(double xOffset, double yOffset) {
	InputRelay::process(input);
	//	InputRelay::scrollCallback(xOffset, yOffset);
}

void Window::cursorPosCallback(double x, double y) {
	InputRelay::process(input);
	//	InputRelay::cursorPosCallback(x, y);
}
