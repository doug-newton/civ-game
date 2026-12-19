#include "glad_and_glfw.h"
#include "Window.h"

const InputState& Window::pollEvents() {
	glfwPollEvents();
	scanKeyboard();
	return input;
}

void Window::clearEvents() {
	input.resetChanges();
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

	std::size_t mouseLookup { 0 };

	switch (button) {
		case GLFW_MOUSE_BUTTON_LEFT: mouseLookup = std::size_t(Mouse::LEFT); break;
		case GLFW_MOUSE_BUTTON_RIGHT: mouseLookup = std::size_t(Mouse::RIGHT); break;
		case GLFW_MOUSE_BUTTON_MIDDLE: mouseLookup = std::size_t(Mouse::MIDDLE); break;
		default: return;
	}

	input.mouseDown[mouseLookup] = down;
	input.mousePressed[mouseLookup] = down;
	input.mouseReleased[mouseLookup] = !down;
}

void Window::scrollCallback(double xOffset, double yOffset) {
	input.scrollAmount = { xOffset, yOffset };
	input.scrolled = true;
}

void Window::cursorPosCallback(double x, double y) {
	glm::vec2 newPos(static_cast<float>(x), static_cast<float>(y));
	input.mouseMoved = true;
	input.mouseDelta = newPos - input.mousePosition;
	input.mousePosition = newPos;
}

namespace {
	struct KeyboardMapping {
		std::size_t lookup;
		int glfwKey;
	};
	constexpr KeyboardMapping keyboardMapping[] = {
		{ std::size_t(Keyboard::W), GLFW_KEY_W },
		{ std::size_t(Keyboard::A), GLFW_KEY_A },
		{ std::size_t(Keyboard::S), GLFW_KEY_S },
		{ std::size_t(Keyboard::D), GLFW_KEY_D },
		{ std::size_t(Keyboard::LEFT), GLFW_KEY_LEFT },
		{ std::size_t(Keyboard::RIGHT), GLFW_KEY_RIGHT },
		{ std::size_t(Keyboard::UP), GLFW_KEY_UP },
		{ std::size_t(Keyboard::DOWN), GLFW_KEY_DOWN },
		{ std::size_t(Keyboard::ESCAPE), GLFW_KEY_ESCAPE },
		{ std::size_t(Keyboard::CTRL), GLFW_KEY_LEFT_CONTROL },
		{ std::size_t(Keyboard::SHIFT), GLFW_KEY_LEFT_SHIFT }
	};
};

void Window::scanKeyboard() {
	for (const KeyboardMapping& mapping: keyboardMapping) {

		bool down = glfwGetKey(window, mapping.glfwKey) == GLFW_PRESS;
		bool pressed = !input.keyDown[mapping.lookup] && down;
		bool released = !down && input.keyDown[mapping.lookup];

		input.keyDown[mapping.lookup] = down;
		input.keyPressed[mapping.lookup] = pressed;
		input.keyReleased[mapping.lookup] = released;
	}
}
