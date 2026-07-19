#include "InputListener.h"
#include "InputRelay.h"

InputListener::~InputListener() {
	if (InputRelay::isListener(this)) {
		InputRelay::provideListener(nullptr);
	}
}

void InputListener::windowSizeCallback(float width, float heigth) { }

void InputListener::keyCallback(int key, int scanCode, int action, int mods) { }

void InputListener::clickCallback(int button, int action, int mods, float x, float y) { }

void InputListener::scrollCallback(double xOffset, double yOffset) { }

void InputListener::cursorPosCallback(double x, double y) { }
