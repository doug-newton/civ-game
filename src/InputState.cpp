#include "InputState.h"

//	MOUSE BUTTONS

bool InputState::mouseIsDown(Mouse button) const {
	return mouseDown[std::size_t(button)];
}

bool InputState::mouseWasPressed(Mouse button) const {
	return mousePressed[std::size_t(button)];
}

bool InputState::mouseWasReleased(Mouse button) const {
	return mouseReleased[std::size_t(button)];
}

//	MOUSE POSITION

const glm::vec2& InputState::getMousePosition() const {
	return mousePosition;
}

bool InputState::mouseWasMoved() const {
	return mouseMoved;
}

//	SCROLLING

bool InputState::hasScrolled() const {
	return scrolled;
}

const glm::dvec2& InputState::getScrollAmount() const {
	return scrollAmount;
}

//	KEYBOARD

bool InputState::keyIsDown(Keyboard key) const {
	return keyDown[std::size_t(key)];
}

bool InputState::keyWasPressed(Keyboard key) const {
	return keyPressed[std::size_t(key)];
}

bool InputState::keyWasReleased(Keyboard key) const {
	return keyReleased[std::size_t(key)];
}

//	WINDOW SIZE

const glm::vec2& InputState::getWindowSize() const {
	return windowSize;
}

const bool InputState::windowWasResized() const {
	return windowResized;
}

void InputState::resetChanges() {
	//	MOUSE BUTTONS
	mousePressed.reset();
	mouseReleased.reset();

	//	MOUSE POSITION
	mouseMoved = false;
	mouseDelta = { 0.0f, 0.0f };

	//	SCROLLING
	scrolled = false;
	scrollAmount = { 0.0, 0.0 };

	//	KEYBOARD
	keyPressed.reset();
	keyReleased.reset();

	//	WINDOW
	windowResized = false;
}
