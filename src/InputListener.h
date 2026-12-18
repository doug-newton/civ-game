#ifndef INPUT_LISTENER_H
#define INPUT_LISTENER_H

#include "InputState.h"

class InputListener {
	public:
		virtual ~InputListener();

		void process(const InputState& input);

	protected:
		virtual void windowSizeCallback(const InputState& input);
		virtual void keyCallback(const InputState& input);
		virtual void clickCallback(const InputState& input);
		virtual void scrollCallback(const InputState& input);
		virtual void cursorPosCallback(const InputState& input);
};

#endif
