#ifndef WINDOW_H
#define WINDOW_H

#include "InputSource.h"
#include "InputState.h"

struct GLFWwindow;

class Window: public InputSource {

	public:

		Window(const char *title, int width, int height);
		~Window();

		void onListenerChanged() override;

		bool shouldClose();
		void pollEvents();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);

		static void staticWindowSizeCallback(GLFWwindow *window, int width, int height);
		static void staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods);
		static void staticMouseButtonCallback(GLFWwindow *window, int mouse, int action, int mods);
		static void staticScrollCallback(GLFWwindow *window, double xOffset, double yOffset);
		static void staticCursorPosCallback(GLFWwindow *window, double x, double y);

	private:

		void windowSizeCallback(int width, int height);
		void keyCallback(int key, int scanCode, int action, int mods);
		void mouseButtonCallback(int button, int action, int mods);
		void scrollCallback(double xOffset, double yOffset);
		void cursorPosCallback(double x, double y);

		GLFWwindow *window;

		InputState input;

};

#endif
