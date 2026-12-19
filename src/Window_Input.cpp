#include "glad_and_glfw.h"
#include "Window.h"

const InputState& Window::pollEvents() {
	return poller.pollEvents();
}

void Window::clearEvents() {
	poller.clearEvents();
}

