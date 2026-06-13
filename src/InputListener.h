#ifndef INPUT_LISTENER_H
#define INPUT_LISTENER_H

class InputListener {
	public:
		virtual void keyCallback(int key, int scanCode, int action, int mods) = 0;
		virtual void clickCallback(float x, float y) = 0;
		virtual ~InputListener() = default;
};

#endif
