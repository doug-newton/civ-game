#include "glad_and_glfw.h"
#include <stdexcept>
#include "InputPoller.h"

InputPoller *InputPoller::instance = nullptr;

InputPoller::InputPoller(Window& window)
	:
		window(window),
		glfwWindowHandle(window.glfwWindowHandle)
{
	if (instance != nullptr) {
		throw std::logic_error("only one InputPoller allowed");
	}

	instance = this;

	glfwSetInputMode(glfwWindowHandle, GLFW_STICKY_KEYS, GLFW_TRUE);

	glfwSetWindowSizeCallback(glfwWindowHandle, InputPoller::windowSizeCallback);
	glfwSetMouseButtonCallback(glfwWindowHandle, InputPoller::mouseButtonCallback);
	glfwSetScrollCallback(glfwWindowHandle, InputPoller::scrollCallback);
	glfwSetCursorPosCallback(glfwWindowHandle, InputPoller::cursorPosCallback);

	initInputState();
}

InputPoller::~InputPoller() {
	instance = nullptr;
	glfwSetWindowSizeCallback(glfwWindowHandle, nullptr);
	glfwSetMouseButtonCallback(glfwWindowHandle, nullptr);
	glfwSetScrollCallback(glfwWindowHandle, nullptr);
	glfwSetCursorPosCallback(glfwWindowHandle, nullptr);
}

const InputState& InputPoller::getInput() {
	scanKeyboard();
	return input;
}

void InputPoller::clearEvents() {
	input.resetChanges();
}

glm::vec2 InputPoller::getCurrentWindowSize() {
	return input.windowSize;
}

void InputPoller::initInputState() {
	double mouseX, mouseY;
	glfwGetCursorPos(glfwWindowHandle, &mouseX, &mouseY);
	input.mousePosition = { static_cast<float>(mouseX), static_cast<float>(mouseY) };

	input.windowSize = window.getSize();
	input.windowResized = true;
}

void InputPoller::windowSizeCallback(GLFWwindow *glfwWindowHandle, int width, int height) {
	instance->input.windowSize = { static_cast<float>(width), static_cast<float>(height) };
	instance->input.windowResized = true;
	instance->window.updateViewport();
}

void InputPoller::mouseButtonCallback(GLFWwindow *glfwWindowHandle, int button, int action, int mods) {
	bool down = action == GLFW_PRESS;

	std::size_t mouseLookup { 0 };

	switch (button) {
		case GLFW_MOUSE_BUTTON_LEFT: mouseLookup = std::size_t(Mouse::LEFT); break;
		case GLFW_MOUSE_BUTTON_RIGHT: mouseLookup = std::size_t(Mouse::RIGHT); break;
		case GLFW_MOUSE_BUTTON_MIDDLE: mouseLookup = std::size_t(Mouse::MIDDLE); break;
		default: return;
	}

	instance->input.mouseDown[mouseLookup] = down;
	instance->input.mousePressed[mouseLookup] = down;
	instance->input.mouseReleased[mouseLookup] = !down;
}

void InputPoller::scrollCallback(GLFWwindow *glfwWindowHandle, double xOffset, double yOffset) {
	instance->input.scrollAmount = { xOffset, yOffset };
	instance->input.scrolled = true;
}

void InputPoller::cursorPosCallback(GLFWwindow *glfwWindowHandle, double x, double y) {
	glm::vec2 newPos(static_cast<float>(x), static_cast<float>(y));
	instance->input.mouseMoved = true;
	instance->input.mouseDelta = newPos - instance->input.mousePosition;
	instance->input.mousePosition = newPos;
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

		bool down = glfwGetKey(glfwWindowHandle, mapping.glfwKey) == GLFW_PRESS;
		bool pressed = !input.keyDown[mapping.lookup] && down;
		bool released = !down && input.keyDown[mapping.lookup];

		input.keyDown[mapping.lookup] = down;
		input.keyPressed[mapping.lookup] = pressed;
		input.keyReleased[mapping.lookup] = released;
	}
}
