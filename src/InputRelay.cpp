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

	//	inputSource->onListenerChanged();
}

bool InputRelay::isListener(InputListener *listener) {
	return listener == inputListener;
}

void InputRelay::process(const InputState& input) {
	if (inputListener == nullptr) {
		return;
	}

	inputListener->process(input);
}
