#ifndef INPUT_POLLER_H
#define INPUT_POLLER_H

#include "InputState.h"

class Window;
struct GLFWwindow;

class InputPoller {

	public:

		InputPoller(Window *window);

		void init(GLFWwindow *glfwWindow, int width, int height);

		const InputState& pollEvents();
		void clearEvents();
		glm::vec2 getCurrentWindowSize();

		static void staticWindowSizeCallback(GLFWwindow *glfwWindow, int width, int height);
		static void staticMouseButtonCallback(GLFWwindow *glfwWindow, int mouse, int action, int mods);
		static void staticScrollCallback(GLFWwindow *glfwWindow, double xOffset, double yOffset);
		static void staticCursorPosCallback(GLFWwindow *glfwWindow, double x, double y);

	private:

		void windowSizeCallback(int width, int height);
		void mouseButtonCallback(int button, int action, int mods);
		void scrollCallback(double xOffset, double yOffset);
		void cursorPosCallback(double x, double y);
		void scanKeyboard();

		Window *window;
		GLFWwindow *glfwWindow;

		InputState input;

};

#endif
