#ifndef INPUT_POLLER_H
#define INPUT_POLLER_H

#include "InputState.h"
#include "Window.h"

class Window;
struct GLFWwindow;

class InputPoller {

	public:

		InputPoller(Window& window);
		~InputPoller();

		const InputState& getInput();
		void clearEvents();
		glm::vec2 getCurrentWindowSize();

	private:

		void initInputState();

		static void staticWindowSizeCallback(GLFWwindow *glfwWindowHandle, int width, int height);
		void windowSizeCallback(int width, int height);

		static void staticMouseButtonCallback(GLFWwindow *glfwWindowHandle, int mouse, int action, int mods);
		void mouseButtonCallback(int button, int action, int mods);

		static void staticScrollCallback(GLFWwindow *glfwWindowHandle, double xOffset, double yOffset);
		void scrollCallback(double xOffset, double yOffset);

		static void staticCursorPosCallback(GLFWwindow *glfwWindowHandle, double x, double y);
		void cursorPosCallback(double x, double y);

		void scanKeyboard();

		Window& window;
		GLFWwindow *glfwWindowHandle;

		InputState input;

};

#endif
