#ifndef INPUT_LISTENER_H
#define INPUT_LISTENER_H

class InputListener {
	public:
		virtual ~InputListener();
		virtual void windowSizeCallback(float width, float height);
		virtual void keyCallback(int key, int scanCode, int action, int mods);
		virtual void clickCallback(int button, int action, int mods, float x, float y);
		virtual void scrollCallback(double xOffset, double yOffset);
		virtual void cursorPosCallback(double x, double y);
};

#endif
