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

	glfwSetWindowSizeCallback(glfwWindowHandle, InputPoller::windowSizeCallback);
	glfwSetMouseButtonCallback(glfwWindowHandle, InputPoller::mouseButtonCallback);
	glfwSetScrollCallback(glfwWindowHandle, InputPoller::scrollCallback);
	glfwSetCursorPosCallback(glfwWindowHandle, InputPoller::cursorPosCallback);
	glfwSetKeyCallback(glfwWindowHandle, InputPoller::keyCallback);

	initInputState();
}

InputPoller::~InputPoller() {
	instance = nullptr;
	glfwSetWindowSizeCallback(glfwWindowHandle, nullptr);
	glfwSetMouseButtonCallback(glfwWindowHandle, nullptr);
	glfwSetScrollCallback(glfwWindowHandle, nullptr);
	glfwSetCursorPosCallback(glfwWindowHandle, nullptr);
	glfwSetKeyCallback(glfwWindowHandle, nullptr);
}

const InputState& InputPoller::getInput() {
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
	Mouse mouse = Mouse::COUNT;

	switch (button) {
		case GLFW_MOUSE_BUTTON_LEFT: mouse = Mouse::LEFT; break;
		case GLFW_MOUSE_BUTTON_RIGHT: mouse = Mouse::RIGHT; break;
		case GLFW_MOUSE_BUTTON_MIDDLE: mouse = Mouse::MIDDLE; break;
		default: return;
	}

	std::size_t lookup = std::size_t(mouse);
	bool down = action == GLFW_PRESS;

	instance->input.mouseDown[lookup] = down;
	instance->input.mousePressed[lookup] = down;
	instance->input.mouseReleased[lookup] = !down;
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

void InputPoller::keyCallback(GLFWwindow *glfwWindowHandle, int key, int scancode, int action, int mods) {
	Keyboard keyboard = Keyboard::COUNT;

	switch (key) {
		case GLFW_KEY_W: keyboard = Keyboard::W; break;
		case GLFW_KEY_A: keyboard = Keyboard::A; break;
		case GLFW_KEY_S: keyboard = Keyboard::S; break;
		case GLFW_KEY_D: keyboard = Keyboard::D; break;
		case GLFW_KEY_LEFT: keyboard = Keyboard::LEFT; break;
		case GLFW_KEY_RIGHT: keyboard = Keyboard::RIGHT; break;
		case GLFW_KEY_UP: keyboard = Keyboard::UP; break;
		case GLFW_KEY_DOWN: keyboard = Keyboard::DOWN; break;
		case GLFW_KEY_ESCAPE: keyboard = Keyboard::ESCAPE; break;
		case GLFW_KEY_LEFT_CONTROL: keyboard = Keyboard::CTRL; break;
		case GLFW_KEY_LEFT_SHIFT: keyboard = Keyboard::SHIFT; break;
		default: return;
	}

	std::size_t lookup = std::size_t(keyboard);

	// action is either GLFW_PRESS, GLFW_REPEAT, or GLFW_RELEASE

	instance->input.keyDown[lookup] = action != GLFW_RELEASE;
	instance->input.keyPressed[lookup] = action == GLFW_PRESS;
	instance->input.keyReleased[lookup] = action == GLFW_RELEASE;
}
