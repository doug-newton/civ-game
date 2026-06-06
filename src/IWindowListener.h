#ifndef I_CONTEXT_HANDLER_H
#define I_CONTEXT_HANDLER_H

class IWindowListener {
	public:
		virtual void keyCallback(int key, int scanCode, int action, int mods) = 0;
		virtual ~IWindowListener();
};

#endif
