#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include "GameState.h"
#include "Camera.h"
#include "World.h"
#include "MovementSystem.h"
#include "RenderingSystem.h"
#include "SelectionSystem.h"
#include "TargetingSystem.h"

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

		void initVillagers(std::size_t numVillagers);

		Camera camera;

		World world;

		MovementSystem movementSystem;
		RenderingSystem renderingSystem;
		SelectionSystem selectionSystem;
		TargetingSystem targetingSystem;

		static constexpr std::size_t MAX_ENTITIES { 100 };
};

#endif
