#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <memory>
#include <glm/glm.hpp>
#include "Shader.h"
#include "Vao.h"

class Game;

class GameState {
	public:
		GameState(Game* game);
		virtual ~GameState();
		virtual void keyCallback(int key, int scanCode, int action, int mods) = 0;
		virtual void loop() = 0;
	protected:
		Game *game;
};

class GameStateA : public GameState {
	public:

		GameStateA(Game* game);
		virtual ~GameStateA();

		void keyCallback(int key, int scanCode, int action, int mods) override;

		void loop() override;

	private:

		std::unique_ptr<Shader> shader;
		std::unique_ptr<Vao> vao;
		glm::mat4 model;
};

class GameStateB : public GameState {
	public:

		GameStateB(Game* game);
		virtual ~GameStateB();

		void keyCallback(int key, int scanCode, int action, int mods) override;

		void loop() override;

	private:

		std::unique_ptr<Shader> shader;
		std::unique_ptr<Vao> vao;
		glm::mat4 model;
};

#endif
