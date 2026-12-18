#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <memory>
#include "GameState.h"
#include "Shader.h"
#include <glm/glm.hpp>
#include "Camera.h"
#include "Villager.h"
#include "VillagerPool.h"
#include "VillagerMovementSystem.h"
#include "VillagerRenderingSystem.h"
#include "VillagerSelectionSystem.h"
#include "VillagerTargetingSystem.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		void loop(float delta) override;

		void windowSizeCallback(const InputState& input) override;
		void keyCallback(const InputState& input) override;
		void scrollCallback(const InputState& input) override;
		void cursorPosCallback(const InputState& input) override;
		void clickCallback(const InputState& input) override;

	private:

		glm::vec2 getWorldPosition(float screenX, float screenY);

		std::shared_ptr<Shader> textureShader;
		std::shared_ptr<Shader> dragBoxShader;
		std::shared_ptr<Shader> villagerShader;

		glm::mat4 projection;
		glm::mat4 windowProjection;
		glm::mat4 model;

		Camera camera;

		VillagerPool villagerPool;

		VillagerMovementSystem villagerMovementSystem;
		VillagerRenderingSystem villagerRenderingSystem;
		VillagerSelectionSystem villagerSelectionSystem;
		VillagerTargetingSystem villagerTargetingSystem;
};

#endif
