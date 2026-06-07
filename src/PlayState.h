#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <memory>
#include "GameState.h"
#include "Shader.h"
#include "Vao.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		virtual ~PlayState();
		virtual void loop() override;
		virtual void keyCallback(int key, int scanCode, int action, int mods) override;

	private:

		std::unique_ptr<Shader> program;
		std::unique_ptr<Vao> vao;
		glm::mat4 model;

};

#endif
