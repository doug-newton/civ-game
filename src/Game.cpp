#include "Game.h"

#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

Game::Game()
	:
		window("GLFW Window", 640, 480),
		gameStateA(std::make_unique<GameStateA>(this)),
		gameStateB(std::make_unique<GameStateB>(this)),
		currentState(gameStateA.get())
{
	window.setListener(this);
}

Game::~Game() {
}

void Game::run() {
	while (!window.shouldClose()) {
		window.pollEvents();
		window.clear();

		currentState->loop();

		window.swapBuffers();
	}
}

void Game::keyCallback(int key, int scanCode, int action, int mods) {
	currentState->keyCallback(key, scanCode, action, mods);
}

void Game::requestClose() {
	window.setShouldClose(true);
}

void Game::requestState(GameStateEnum value) {
	std::cout << "requestState has been called!!\n";

	switch (value) {

		case GameStateEnum::GAME_STATE_A:
			std::cout << "switching to GAME_STATE_A\n";
			setCurrentState(gameStateA.get());
			break;

		case GameStateEnum::GAME_STATE_B:
			std::cout << "switching to GAME_STATE_B\n";
			setCurrentState(gameStateB.get());
			break;

		default:
		break;
	}
}

void Game::setCurrentState(GameState *state) {
	this->currentState = state;
}
