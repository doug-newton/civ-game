#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>
#include <unordered_map>

#include "IWindowListener.h"
#include "Window.h"
#include "GameStateEnum.h"
#include "GameState.h"

class Game: public IWindowListener {

	public:

		Game();
		~Game();

		void run();

		virtual void keyCallback(int key, int scanCode, int action, int mods);

		void setGameState(GameStateEnum e);

	private:

		Window window;

		std::unordered_map<GameStateEnum, std::unique_ptr<GameState>> gameStates;

		GameState *currentGameState;

};

#endif
