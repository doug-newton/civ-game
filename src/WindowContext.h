#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "gl_init.h"
#include <string>
#include <stdexcept>

struct WindowContextArgs {
	std::string title;
	int w;
	int h;
};

class WindowContext {

	public:

		static void setArgs(const std::string& title, int w, int h);
		static WindowContext& getInstance();

		WindowContext(WindowContext&& other) = delete;
		WindowContext& operator=(WindowContext&& other) = delete;

		WindowContext(const WindowContext& other) = delete;
		WindowContext& operator=(const WindowContext& other) = delete;

		void run();

	private:

		WindowContext();
		~WindowContext();

		static WindowContextArgs args;

		GLFWwindow *window;

};

#endif
