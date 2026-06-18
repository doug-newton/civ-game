#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <memory>
#include "GameState.h"
#include "Shader.h"
#include "Vao.h"
#include "ResourceProvider.h"
#include <glm/glm.hpp>
#include "Camera.h"
#include "Texture.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		void loop() override;

		void windowSizeCallback(float width, float height) override;
		void keyCallback(int key, int scanCode, int action, int mods) override;
		void scrollCallback(double xOffset, double yOffset) override;
		void cursorPosCallback(double x, double y) override;

	private:

		std::shared_ptr<Shader> shader;
		glm::mat4 projection;
		std::shared_ptr<Vao> vao;
		std::shared_ptr<Texture> texture;
		glm::mat4 model;

		Camera camera;

};

#endif
