#include "InputRelay.h"

InputListener* InputRelay::inputListener = nullptr;

void InputRelay::provideListener(InputListener *listener) {
	inputListener = listener;
}

void InputRelay::keyCallback(int key, int scanCode, int action, int mods) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->keyCallback(key, scanCode, action, mods);
}

void InputRelay::clickCallback(float x, float y) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->clickCallback(x, y);
}
