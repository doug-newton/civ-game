#include "GameState.h"
#include "Game.h"

GameState::GameState(Game *game)
	:
		game(game)
{
}

void GameState::setGameState(GameStateEnum e) {
	game->setGameState(e);
}

void GameState::quitGame() {
	game->quit();
}
