#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <memory>
#include "GameState.h"
#include "Shader.h"
#include "Vao.h"
#include "ResourceProvider.h"
#include <glm/glm.hpp>
#include "Camera.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		void loop() override;
		void keyCallback(int key, int scanCode, int action, int mods) override;
		void scrollCallback(double xOffset, double yOffset) override;

	private:

		std::shared_ptr<Shader> shader;
		glm::mat4 projection;
		std::shared_ptr<Vao> vao;
		glm::mat4 model;
		glm::vec3 color;

		Camera camera;

};

#endif
