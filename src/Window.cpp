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
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);

	glfwSetWindowUserPointer(window, this);

	glfwSetWindowSizeCallback(window, Window::staticWindowSizeCallback);
	glfwSetMouseButtonCallback(window, Window::staticMouseButtonCallback);
	glfwSetScrollCallback(window, Window::staticScrollCallback);
	glfwSetCursorPosCallback(window, Window::staticCursorPosCallback);

	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;

	InputRelay::registerSource(this);
}

Window::~Window() {
	glfwDestroyWindow(window);
}

void Window::onListenerChanged() {
	int width, height;
	glfwGetWindowSize(window, &width, &height);

	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;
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
		{ Keyboard::W, GLFW_KEY_W },
		{ Keyboard::A, GLFW_KEY_A },
		{ Keyboard::S, GLFW_KEY_S },
		{ Keyboard::D, GLFW_KEY_D },
		{ Keyboard::LEFT, GLFW_KEY_LEFT },
		{ Keyboard::RIGHT, GLFW_KEY_RIGHT },
		{ Keyboard::UP, GLFW_KEY_UP },
		{ Keyboard::DOWN, GLFW_KEY_DOWN },
		{ Keyboard::ESCAPE, GLFW_KEY_ESCAPE },
		{ Keyboard::CTRL, GLFW_KEY_LEFT_CONTROL },
		{ Keyboard::SHIFT, GLFW_KEY_LEFT_SHIFT }
	};
	struct MouseMapping {
		Mouse button;
		int glfwButton;
	};
	constexpr MouseMapping mouseMappings[] = {
		{ Mouse::LEFT, GLFW_MOUSE_BUTTON_LEFT },
		{ Mouse::RIGHT, GLFW_MOUSE_BUTTON_RIGHT },
		{ Mouse::MIDDLE, GLFW_MOUSE_BUTTON_MIDDLE },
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

	input.resetChanges();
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
	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;

	int frame_buffer_w, frame_buffer_h;
	glfwGetFramebufferSize(window, &frame_buffer_w, &frame_buffer_h);
	glViewport(0, 0, frame_buffer_w, frame_buffer_h);
}

void Window::mouseButtonCallback(int button, int action, int mods) {
	bool down = action == GLFW_PRESS;

	for (const MouseMapping& mapping: mouseMappings) {
		if (button == mapping.glfwButton) {
			std::size_t key = std::size_t(mapping.button);
			input.mouseDown[key] = down;
			input.mousePressed[key] = down;
			input.mouseReleased[key] = !down;
			break;
		}
	}
}

void Window::scrollCallback(double xOffset, double yOffset) {
	input.scrollAmount = { xOffset, yOffset };
	input.scrolled = true;
}

void Window::cursorPosCallback(double x, double y) {
	Vec2 newPos(static_cast<float>(x), static_cast<float>(y));
	input.mouseMoved = true;
	input.mouseDelta = newPos - input.mousePosition;
	input.mousePosition = newPos;
}
