#include "InputState.h"

bool InputState::keyIsDown(Keyboard key) const {
	return keyDown[std::size_t(key)];
}

bool InputState::keyWasPressed(Keyboard key) const {
	return keyPressed[std::size_t(key)];
}

bool InputState::keyWasReleased(Keyboard key) const {
	return keyReleased[std::size_t(key)];
}
