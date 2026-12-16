#ifndef INPUT_RELAY_H
#define INPUT_RELAY_H

#include "InputSource.h"
#include "InputListener.h"

class InputRelay {
	public:
		static void registerSource(InputSource *source);

		static void provideListener(InputListener *listener);
		static bool isListener(InputListener *listener);

		static void process(const InputState& input);

	private:
		static InputSource *inputSource;
		static InputListener *inputListener;
};

#endif
