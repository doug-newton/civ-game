#include "PlayState.h"
#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"
#include <iostream>

PlayState::PlayState(Game *game)
	:
		GameState(game),
		program(std::make_unique<Shader>(ShaderFactory::loadFromFiles("basic"))),
		vao(std::make_unique<Vao>(VaoFactory::createSquare())),
		model(1.0f)
{
	model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.00f));
}

PlayState::~PlayState() {
	std::cout << "PlayState destructor called\n";
}

void PlayState::loop() {
	program->bind();
	program->setUniform("model", model);
	vao->render();

}

void PlayState::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_M && action == GLFW_PRESS) {
		std::cout << "PlayState: M key detected. Switching to MainMenuState\n";
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}
}
