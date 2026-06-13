#ifndef WINDOW_CONTEXT_H
#define WINDOW_CONTEXT_H

#include "IWindowListener.h"

struct GLFWwindow;

class Window {

	public:

		Window(const char *title, int width, int height);
		~Window();

		void setListener(IWindowListener *listener);

		bool shouldClose();
		void pollEvents();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);

		static void staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods);
		static void staticMouseButtonCallback(GLFWwindow *window, int mouse, int action, int mods);

	private:

		void keyCallback(int key, int scanCode, int action, int mods);
		void mouseButtonCallback(int button, int action, int mods);

		GLFWwindow *window;

		IWindowListener *listener;

};

#endif
