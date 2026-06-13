#include "GameState.h"
#include "Game.h"

GameState::GameState(Game *game)
	:
		game(game)
{
}

GameState::~GameState() { }

void GameState::keyCallback(int key, int scanCode, int action, int mods) { }

void GameState::setGameState(GameStateEnum e) {
	game->setGameState(e);
}
