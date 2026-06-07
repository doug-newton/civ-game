#include "MainMenuState.h"
#include "glad_and_glfw.h"

MainMenuState::MainMenuState(Game *game)
	:
		GameState(game)
{
}

MainMenuState::~MainMenuState() {
}

void MainMenuState::loop() {
}

void MainMenuState::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_P && action == GLFW_PRESS) {
		setGameState(GameStateEnum::PLAY_STATE);
	}
}
