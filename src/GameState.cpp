#include "GameState.h"
#include "Game.h"

GameState::GameState(Game *game)
	:
		game(game)
{
}

GameState::~GameState() { }

void GameState::setGameState(GameStateEnum e) {
	game->setGameState(e);
}
