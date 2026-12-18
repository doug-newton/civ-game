#include "InputListener.h"
#include "InputRelay.h"

InputListener::~InputListener() {
	if (InputRelay::isListener(this)) {
		InputRelay::provideListener(nullptr);
	}
}

void InputListener::process(const InputState& input) {
	windowSizeCallback(input);
	keyCallback(input);
	clickCallback(input);
	scrollCallback(input);
	cursorPosCallback(input);
}

void InputListener::windowSizeCallback(const InputState& input) { }

void InputListener::keyCallback(const InputState& input) { }

void InputListener::clickCallback(const InputState& input) { }

void InputListener::scrollCallback(const InputState& input) { }

void InputListener::cursorPosCallback(const InputState& input) { }
