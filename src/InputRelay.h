#ifndef INPUT_RELAY_H
#define INPUT_RELAY_H

#include "InputListener.h"

class InputRelay {
	public:
		static void provideListener(InputListener *listener);
		static bool isListener(InputListener *listener);

		static void keyCallback(int key, int scanCode, int action, int mods);
		static void clickCallback(float x, float y);

	private:
		static InputListener *inputListener;
};

#endif
