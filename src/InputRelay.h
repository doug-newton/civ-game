#ifndef INPUT_RELAY_H
#define INPUT_RELAY_H

#include "InputSource.h"
#include "InputListener.h"

class InputRelay {
	public:
		static void registerSource(InputSource *source);

		static void provideListener(InputListener *listener);
		static bool isListener(InputListener *listener);

		static void windowSizeCallback(float width, float height);
		static void keyCallback(int key, int scanCode, int action, int mods);
		static void clickCallback(int button, int action, int mods, float x, float y);
		static void scrollCallback(double xOffset, double yOffset);
		static void cursorPosCallback(double x, double y);

	private:
		static InputSource *inputSource;
		static InputListener *inputListener;
};

#endif
