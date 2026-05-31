#include <iostream>
#include "gl_init.h"
#include "shaders.h"
#include "vao.h"
#include "MainMenu.h"

MainMenu *mainMenuPtr;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void processInput(GLFWwindow *window);

int main(int argc, char **argv) {

	GLFWwindow* window = nullptr;

	try {
		initGLFW();
		window = createWindow("GLFW Window", 640, 480);
	} catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
		return 1;
	}

	try {
		{
			MainMenu mainMenu;
			mainMenuPtr = &mainMenu;

			glfwSetMouseButtonCallback(window, mouseButtonCallback);

			while (!glfwWindowShouldClose(window) && mainMenuPtr->isRunning()) {
				processInput(window);

				mainMenu.render();

				glfwSwapBuffers(window);
				glfwPollEvents();
			}
		}
	}
	catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
		glfwTerminate();
		return 1;
	}

	glfwTerminate();

	return 0;
}

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
		double x, y;
		glfwGetCursorPos(window, &x, &y);
		mainMenuPtr->onClick(x, y);
	}
}
