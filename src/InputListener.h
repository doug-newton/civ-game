#ifndef INPUT_LISTENER_H
#define INPUT_LISTENER_H

#include "InputState.h"

class InputListener {
	public:
		virtual ~InputListener();

		void process(const InputState& input);

	protected:
		virtual void windowSizeCallback(float width, float height);
		virtual void keyCallback(const InputState& input);
		virtual void clickCallback(int button, int action, int mods, float x, float y);
		virtual void scrollCallback(double xOffset, double yOffset);
		virtual void cursorPosCallback(double x, double y);
};

#endif
