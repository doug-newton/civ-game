#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <memory>
#include "GameState.h"
#include "Shader.h"
#include "Vao.h"
#include "ResourceProvider.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		virtual ~PlayState();
		virtual void loop() override;
		virtual void keyCallback(int key, int scanCode, int action, int mods) override;

	private:

		std::shared_ptr<Shader> shader;
		std::shared_ptr<Vao> vao;
		glm::mat4 model;
		glm::vec3 color;

};

#endif
