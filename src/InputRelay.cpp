#include "InputRelay.h"

InputSource* InputRelay::inputSource = nullptr;
InputListener* InputRelay::inputListener = nullptr;

void InputRelay::registerSource(InputSource *source) {
	inputSource = source;
}

void InputRelay::provideListener(InputListener *listener) {
	inputListener = listener;

	if (inputListener == nullptr || inputSource == nullptr) {
		return;
	}

	inputSource->onListenerChanged();
}

bool InputRelay::isListener(InputListener *listener) {
	return listener == inputListener;
}

void InputRelay::windowSizeCallback(float width, float height) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->windowSizeCallback(width, height);
}

void InputRelay::keyCallback(int key, int scanCode, int action, int mods) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->keyCallback(key, scanCode, action, mods);
}

void InputRelay::clickCallback(int button, int action, int mods, float x, float y) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->clickCallback(button, action, mods, x, y);
}

void InputRelay::scrollCallback(double xOffset, double yOffset) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->scrollCallback(xOffset, yOffset);
}

void InputRelay::cursorPosCallback(double x, double y) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->cursorPosCallback(x, y);
}
