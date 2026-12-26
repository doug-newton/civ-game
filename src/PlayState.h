#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include "GameState.h"
#include "Camera.h"
#include "VillagerPool.h"
#include "World.h"
#include "VillagerMovementSystem.h"
#include "VillagerRenderingSystem.h"
#include "VillagerSelectionSystem.h"
#include "VillagerTargetingSystem.h"

#include <cstddef>

class PlayState : public GameState {

	public:

		PlayState(Game *game);

		void handleInput(const InputState& input) override;
		void frameUpdate(float delta) override;
		void fixedUpdate(float fixedDelta) override;
		void render() override;

		void updateWindowSize(glm::vec2 windowSize) override;
		void handleKeyboard(const InputState& input);

	private:

		Camera camera;

		VillagerPool villagerPool;
		World world;

		VillagerMovementSystem villagerMovementSystem;
		VillagerRenderingSystem villagerRenderingSystem;
		VillagerSelectionSystem villagerSelectionSystem;
		VillagerTargetingSystem villagerTargetingSystem;

		static constexpr std::size_t MAX_ENTITIES { 100 };
};

#endif
