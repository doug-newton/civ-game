#ifndef GAME_STATE_H
#define GAME_STATE_H

enum class GameStateEnum {
	MAIN_MENU_STATE,
	PLAY_STATE
};

class Game;

class GameState {

	public:

		GameState(Game *game);
		virtual ~GameState();

		virtual void loop() = 0;
		virtual void keyCallback(int key, int scanCode, int action, int mods) = 0;

	protected:

		void setGameState(GameStateEnum e);

	private:

		Game *game;

};

#endif
