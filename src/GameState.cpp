#include "GameState.h"
#include "Game.h"

GameState::GameState(Game *game)
	:
		game(game)
{
}

void GameState::keyCallback(int key, int scanCode, int action, int mods) { }

void GameState::clickCallback(float x, float y) { }

void GameState::setGameState(GameStateEnum e) {
	game->setGameState(e);
}

void GameState::quitGame() {
	game->quit();
}
