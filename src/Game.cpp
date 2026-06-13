#include "Game.h"

#include "glad_and_glfw.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "MainMenuState.h"
#include "PlayState.h"

Game::Game()
	:
		window("GLFW Window", 640, 480),
		gameStates(),
		currentGameState(nullptr)
{
	gameStates[GameStateEnum::MAIN_MENU_STATE] = std::make_unique<MainMenuState>(this);
	gameStates[GameStateEnum::PLAY_STATE] = std::make_unique<PlayState>(this);
	setGameState(GameStateEnum::MAIN_MENU_STATE);

	window.setInputListener(this);

	ResourceProvider::provideShaderManager(&shaderManager);
	ResourceProvider::provideVaoManager(&vaoManager);
}

void Game::run() {
	while (!window.shouldClose()) {
		window.pollEvents();
		window.clearBuffers();

		currentGameState->loop();

		window.swapBuffers();
	}
}

void Game::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		window.setShouldClose(true);
	}

	currentGameState->keyCallback(key, scanCode, action, mods);
}

void Game::clickCallback(float x, float y) {
	currentGameState->clickCallback(x, y);
}

void Game::setGameState(GameStateEnum e) {
	std::unordered_map<GameStateEnum, std::unique_ptr<GameState>>::iterator result = gameStates.find(e);

	if (result == gameStates.end()) {
		return;
	}

	currentGameState = (*result).second.get();
}
