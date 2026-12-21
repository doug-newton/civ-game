#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "InputState.h"

enum class GameStateEnum {
	MAIN_MENU_STATE,
	PLAY_STATE
};

class Game;

class GameState {

	public:

		GameState(Game *game);
		virtual ~GameState() = default;

		virtual void handleInput(const InputState& input);
		virtual void frameUpdate(float delta);
		virtual void fixedUpdate(float fixedDelta);
		virtual void render();

		virtual void updateWindowSize(glm::vec2 windowSize) = 0;

	protected:

		void setGameState(GameStateEnum e);
		void quitGame();

	private:

		Game *game;

};

#endif
