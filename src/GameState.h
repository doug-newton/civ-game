#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "InputListener.h"

enum class GameStateEnum {
	MAIN_MENU_STATE,
	PLAY_STATE
};

class Game;

class GameState: public InputListener {

	public:

		GameState(Game *game);

		virtual void loop() = 0;

		void keyCallback(int key, int scanCode, int action, int mods) override;
		void clickCallback(float x, float y) override;

	protected:

		void setGameState(GameStateEnum e);
		void quitGame();

	private:

		Game *game;

};

#endif
