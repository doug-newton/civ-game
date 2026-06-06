#include "Game.h"

#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Game::Game()
	:
		window("GLFW Window", 640, 480),
		program(std::make_unique<ShaderProgram>(ShaderFactory::loadFromFiles("basic"))),
		vao(std::make_unique<VertexArrayObject>(VaoFactory::createSquare())),
		model(1.0f)
{
	window.setContextHandler(this);
}

Game::~Game() {
}

void Game::run() {
	model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.00f));

	while (!window.shouldClose()) {
		window.pollEvents();

		program->bind();
		program->setUniform("model", model);
		vao->render();

		window.swapBuffers();
	}
}

void Game::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		window.setShouldClose(true);
	}
}
