#include "MainMenuState.h"
#include "glad_and_glfw.h"
#include <iostream>

MainMenuState::MainMenuState(Game *game)
	:
		GameState(game)
{
}

MainMenuState::~MainMenuState() {
	std::cout << "MainMenuState destructor called\n";
}

void MainMenuState::loop() {
}

void MainMenuState::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_P && action == GLFW_PRESS) {
		std::cout << "MainMenuState: P key detected. Switching to PlayState\n";
		setGameState(GameStateEnum::PLAY_STATE);
	}
}
