#ifndef WINDOW_CONTEXT_H
#define WINDOW_CONTEXT_H

#include "IContextHandler.h"

struct GLFWwindow;

class Window {

	public:

		Window(const char *title, int width, int height);
		~Window();

		void setContextHandler(IContextHandler *handler);

		bool shouldClose();
		void pollEvents();
		void swapBuffers();
		void setShouldClose(bool flag);

		static void staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods);

	private:

		void keyCallback(int key, int scanCode, int action, int mods);

		GLFWwindow *window;

		IContextHandler *handler;

};

#endif
