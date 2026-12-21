#include "GameState.h"
#include "Game.h"

GameState::GameState(Game *game)
	:
		game(game)
{
}

void GameState::handleInput(const InputState&) { }

void GameState::frameUpdate(float) { }

void GameState::fixedUpdate(float) { }

void GameState::render() { }

void GameState::setGameState(GameStateEnum e) {
	game->setGameState(e);
}

void GameState::quitGame() {
	game->quit();
}
