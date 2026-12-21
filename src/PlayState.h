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

		void handleInput(const InputState& input) override;
		void frameUpdate(float delta) override;
		void fixedUpdate(float fixedDelta) override;
		void render() override;

		void handleWindowResize(const InputState& input);
		void updateWindowSize(glm::vec2 windowSize) override;
		void handleKeyboard(const InputState& input);
		void handleMousePosition(const InputState& input);
		void handleMouseButton(const InputState& input);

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
