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

		static void windowSizeCallback(GLFWwindow *glfwWindowHandle, int width, int height);
		static void mouseButtonCallback(GLFWwindow *glfwWindowHandle, int mouse, int action, int mods);
		static void scrollCallback(GLFWwindow *glfwWindowHandle, double xOffset, double yOffset);
		static void cursorPosCallback(GLFWwindow *glfwWindowHandle, double x, double y);
		static void keyCallback(GLFWwindow *glfwWindowHandle, int key, int scancode, int action, int mods);

		Window& window;
		GLFWwindow *glfwWindowHandle;

		InputState input;

		static InputPoller *instance;
};

#endif
