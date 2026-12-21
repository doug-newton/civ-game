#include "Game.h"
#include "glad_and_glfw.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "MainMenuState.h"
#include "PlayState.h"

Game::Game()
	:
		window("GLFW Window", 640, 480),
		poller(window),
		gameStates(),
		currentGameState(nullptr),
		running(true),
		oldTime(0.0f)
{
	gameStates[GameStateEnum::MAIN_MENU_STATE] = std::make_unique<MainMenuState>(this);
	gameStates[GameStateEnum::PLAY_STATE] = std::make_unique<PlayState>(this);
	setGameState(GameStateEnum::PLAY_STATE);

	ResourceProvider::provideShaderManager(&shaderManager);
	ResourceProvider::provideVaoManager(&vaoManager);
	ResourceProvider::provideTextureManager(&textureManager);
}

void Game::run() {
	while (!window.shouldClose() && running) {
		float currentTime = static_cast<float>(glfwGetTime());
		float delta = currentTime - oldTime;
		oldTime = currentTime;

		window.pollEvents();
		window.clearBuffers();

		const InputState& input = poller.getInput();

		currentGameState->handleInput(input);
		currentGameState->update(delta);
		currentGameState->render();

		window.swapBuffers();
		poller.clearEvents();
	}
}

void Game::setGameState(GameStateEnum e) {
	std::unordered_map<GameStateEnum, std::unique_ptr<GameState>>::iterator result = gameStates.find(e);

	if (result == gameStates.end()) {
		return;
	}

	currentGameState = (*result).second.get();
	currentGameState->updateWindowSize(window.getSize());
}

void Game::quit() {
	running = false;
}
