#ifndef WINDOW_CONTEXT_H
#define WINDOW_CONTEXT_H

struct GLFWwindow;

class WindowContext {

	public:

		WindowContext(const char *title, int width, int height);
		~WindowContext();

		bool shouldClose();
		void pollEvents();
		void swapBuffers();

		static void staticKeyCallback(GLFWwindow *window, int key, int scanCode, int action, int mods);

	private:

		void keyCallback(int key, int scanCode, int action, int mods);

		GLFWwindow *window;
};

#endif
