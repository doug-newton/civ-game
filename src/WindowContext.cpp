#include "WindowContext.h"

void WindowContext::setArgs(const std::string& title, int w, int h) {
	args.title = title;
	args.w = w;
	args.h = h;
}

WindowContext& WindowContext::getInstance() {
	static WindowContext instance;

	return instance;
}

WindowContextArgs WindowContext::args;

WindowContext::WindowContext()
	: window(nullptr)
{
	initGLFW();

	window = createWindow(
			args.title.c_str(),
			args.w,
			args.h
	);
}

WindowContext::~WindowContext() {
	glfwTerminate();
}

void WindowContext::run() {
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glfwSwapBuffers(window);
	}
}
