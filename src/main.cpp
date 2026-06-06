#include "glad_and_glfw.h"
#include "GLFWInstance.h"
#include "Game.h"

int main(int argc, char **argv) {
	GLFWInstance glfwInstance;

	Game game;
	game.run();

	return 0;
}
