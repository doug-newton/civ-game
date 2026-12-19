#ifndef WINDOW_H
#define WINDOW_H

#include "InputPoller.h"

struct GLFWwindow;

class Window {

	public:

		Window(const char *title, int width, int height);
		~Window();

		bool shouldClose();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);
		void onResize();

		glm::vec2 getSize();

		void initPoller(InputPoller *poller);

	private:

		void setViewportToFramebufferSize();

		GLFWwindow *glfwWindow;
		int initialWidth, initialHeight;

};

#endif
