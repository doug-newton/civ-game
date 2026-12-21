#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>
#include <unordered_map>

#include "Window.h"
#include "InputPoller.h"
#include "GameState.h"
#include "ResourceProvider.h"
#include "ShaderManager.h"
#include "VaoManager.h"
#include "TextureManager.h"

class Game {

	public:

		Game();

		void run();

		void setGameState(GameStateEnum e);
		void quit();

	private:

		Window window;
		InputPoller poller;

		ShaderManager shaderManager;
		VaoManager vaoManager;
		TextureManager textureManager;

		std::unordered_map<GameStateEnum, std::unique_ptr<GameState>> gameStates;
		GameState *currentGameState;

		bool running;
		double oldTime;

		float fixedAccumulator;

		static constexpr float FIXED_DELTA = 1.0f / 60.0f;
};

#endif
