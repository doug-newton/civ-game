#ifndef WINDOW_H
#define WINDOW_H

#include <glm/vec2.hpp>

struct GLFWwindow;
class InputPoller;

class Window {

	public:

		Window(const char *title, int width, int height);
		~Window();

		void pollEvents();
		bool shouldClose();
		void clearBuffers();
		void swapBuffers();
		void setShouldClose(bool flag);
		glm::vec2 getSize();

		friend class InputPoller;

	private:

		void updateViewport();

		GLFWwindow *glfwWindowHandle;

};

#endif
