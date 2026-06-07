#include "GameState.h"
#include "Game.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "GameStateEnum.h"

GameState::GameState(Game* game)
	:
		game(game)
{
}

GameState::~GameState(){}

GameStateA::GameStateA(Game* game)
	:
		GameState(game),
		shader(std::make_unique<Shader>(ShaderFactory::loadFromFiles("basic"))),
		vao(std::make_unique<Vao>(VaoFactory::createSquare())),
		model(1.0f)
{
	model = glm::translate(model, glm::vec3(-0.19f, -0.10f, 0.00f));
}

GameStateA::~GameStateA() {
}


void GameStateA::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		game->requestClose();
	}
	else if (key == GLFW_KEY_A && action == GLFW_PRESS) {
		game->requestState(GameStateEnum::GAME_STATE_B);
	}
}

void GameStateA::loop() {
	shader->bind();
	shader->setUniform("model", model);
	vao->render();
}

GameStateB::GameStateB(Game* game)
	:
		GameState(game),
		shader(std::make_unique<Shader>(ShaderFactory::loadFromFiles("basic"))),
		vao(std::make_unique<Vao>(VaoFactory::createSquare())),
		model(1.0f)
{
	model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.00f));
}

GameStateB::~GameStateB() {
}

void GameStateB::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		game->requestClose();
	}
	else if (key == GLFW_KEY_A && action == GLFW_PRESS) {
		game->requestState(GameStateEnum::GAME_STATE_A);
	}
}

void GameStateB::loop() {
	shader->bind();
	shader->setUniform("model", model);
	vao->render();
}
