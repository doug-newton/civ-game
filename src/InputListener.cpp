#include "InputListener.h"
#include "InputRelay.h"

InputListener::~InputListener() {
	if (InputRelay::isListener(this)) {
		InputRelay::provideListener(nullptr);
	}
}

void InputListener::process(const InputState& input) {
	keyCallback(input);
}

void InputListener::windowSizeCallback(float width, float heigth) { }

void InputListener::keyCallback(const InputState& input) { }

void InputListener::clickCallback(int button, int action, int mods, float x, float y) { }

void InputListener::scrollCallback(double xOffset, double yOffset) { }

void InputListener::cursorPosCallback(double x, double y) { }
