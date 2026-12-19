#ifndef WINDOW_H
#define WINDOW_H

#include "InputPoller.h"

struct GLFWwindow;

class Window {

		//	Window.cpp
	
	public:

		Window(const char *title, int width, int height);
		~Window();

		bool shouldClose();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);
		void onResize();

		glm::vec2 getSize();

	private:

		void setViewportToFramebufferSize();

		GLFWwindow *glfwWindow;
		InputPoller poller;

		//	Window_Input.cpp

	public:
		
		const InputState& pollEvents();
		void clearEvents();

};

#endif
