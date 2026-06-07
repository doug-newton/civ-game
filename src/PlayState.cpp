#include "PlayState.h"
#include "glad_and_glfw.h"
#include <iostream>

PlayState::PlayState(Game *game)
	:
		GameState(game)
{
}

PlayState::~PlayState() {
	std::cout << "PlayState destructor called\n";
}

void PlayState::loop() {
}

void PlayState::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_M && action == GLFW_PRESS) {
		std::cout << "PlayState: M key detected. Switching to MainMenuState\n";
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}
}
