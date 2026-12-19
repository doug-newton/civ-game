#ifndef WINDOW_H
#define WINDOW_H

#include "InputState.h"

struct GLFWwindow;

class Window {

		//	Window.cpp
	
	public:

		Window(const char *title, int width, int height);
		~Window();

		void setViewportToFramebufferSize();
		bool shouldClose();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);

		glm::vec2 getSize();

	private:

		GLFWwindow *glfwWindow;

		InputState input;

		//	Window_Input.cpp

	public:

		const InputState& pollEvents();
		void clearEvents();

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


};

#endif
