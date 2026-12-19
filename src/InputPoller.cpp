#include "glad_and_glfw.h"
#include "InputPoller.h"
#include "Window.h"

InputPoller::InputPoller(Window *window)
	:
		window(window),
		glfwWindow(nullptr)
{
	window->initPoller(this);
}

void InputPoller::init(GLFWwindow *glfwWindow, int width, int height) {
	this->glfwWindow = glfwWindow;

	glfwSetInputMode(glfwWindow, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetWindowUserPointer(glfwWindow, this);
	glfwSetWindowSizeCallback(glfwWindow, InputPoller::staticWindowSizeCallback);
	glfwSetMouseButtonCallback(glfwWindow, InputPoller::staticMouseButtonCallback);
	glfwSetScrollCallback(glfwWindow, InputPoller::staticScrollCallback);
	glfwSetCursorPosCallback(glfwWindow, InputPoller::staticCursorPosCallback);

	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;
}

const InputState& InputPoller::pollEvents() {
	glfwPollEvents();
	scanKeyboard();
	return input;
}

void InputPoller::clearEvents() {
	input.resetChanges();
}

glm::vec2 InputPoller::getCurrentWindowSize() {
	return input.windowSize;
}

void InputPoller::staticWindowSizeCallback(GLFWwindow *glfwWindow, int width, int height) {
	InputPoller *pollerInstance = static_cast<InputPoller*>(glfwGetWindowUserPointer(glfwWindow));

	if (pollerInstance != nullptr) {
		pollerInstance->windowSizeCallback(width, height);
	}
}

void InputPoller::staticMouseButtonCallback(GLFWwindow *glfwWindow, int button, int action, int mods) {
	InputPoller *pollerInstance = static_cast<InputPoller*>(glfwGetWindowUserPointer(glfwWindow));

	if (pollerInstance != nullptr) {
		pollerInstance->mouseButtonCallback(button, action, mods);
	}
}

void InputPoller::staticScrollCallback(GLFWwindow *glfwWindow, double xOffset, double yOffset) {
	InputPoller *pollerInstance = static_cast<InputPoller*>(glfwGetWindowUserPointer(glfwWindow));

	if (pollerInstance != nullptr) {
		pollerInstance->scrollCallback(xOffset, yOffset);
	}
}

void InputPoller::staticCursorPosCallback(GLFWwindow *glfwWindow, double x, double y) {
	InputPoller *pollerInstance = static_cast<InputPoller*>(glfwGetWindowUserPointer(glfwWindow));

	if (pollerInstance != nullptr) {
		pollerInstance->cursorPosCallback(x, y);
	}
}

void InputPoller::windowSizeCallback(int width, int height) {
	input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	input.windowResized = true;

	window->onResize();
}

void InputPoller::mouseButtonCallback(int button, int action, int mods) {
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

void InputPoller::scrollCallback(double xOffset, double yOffset) {
	input.scrollAmount = { xOffset, yOffset };
	input.scrolled = true;
}

void InputPoller::cursorPosCallback(double x, double y) {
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

void InputPoller::scanKeyboard() {
	for (const KeyboardMapping& mapping: keyboardMapping) {

		bool down = glfwGetKey(glfwWindow, mapping.glfwKey) == GLFW_PRESS;
		bool pressed = !input.keyDown[mapping.lookup] && down;
		bool released = !down && input.keyDown[mapping.lookup];

		input.keyDown[mapping.lookup] = down;
		input.keyPressed[mapping.lookup] = pressed;
		input.keyReleased[mapping.lookup] = released;
	}
}
