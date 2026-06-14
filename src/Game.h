#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>
#include <unordered_map>

#include "InputListener.h"
#include "Window.h"
#include "GameState.h"
#include "ResourceProvider.h"
#include "ShaderManager.h"
#include "VaoManager.h"

class Game: public InputListener {

	public:

		Game();

		void run();

		void keyCallback(int key, int scanCode, int action, int mods);
		void clickCallback(float x, float y) override;

		void setGameState(GameStateEnum e);
		void quit();

	private:

		bool running;

		Window window;

		std::unordered_map<GameStateEnum, std::unique_ptr<GameState>> gameStates;

		GameState *currentGameState;

		ShaderManager shaderManager;
		VaoManager vaoManager;

};

#endif
