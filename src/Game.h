#ifndef GAME_H
#define GAME_H

#include <memory>
#include "IWindowListener.h"
#include "Window.h"
#include "GameStates/GameState.h"
#include "GameStateEnum.h"

class Game: public IWindowListener {

	public:

		Game();
		~Game();

		void run();

		virtual void keyCallback(int key, int scanCode, int action, int mods) override;

		void requestClose();

		void requestState(GameStateEnum value);

	private:

		Window window;
		std::unique_ptr<GameStateA> gameStateA;
		std::unique_ptr<GameStateB> gameStateB;
		GameState *currentState;

		void setCurrentState(GameState *state);

};

#endif
