#include "PlayState.h"

PlayState::PlayState(Game *game)
	:
		GameState(game),
		world(MAX_ENTITIES),
		villagerMovementSystem(world),
		villagerRenderingSystem(world, camera),
		villagerSelectionSystem(world, camera),
		villagerTargetingSystem(world, camera)
{
}

void PlayState::handleInput(const InputState& input) {
	camera.handleInput(input);
	villagerSelectionSystem.handleInput(input);
	villagerTargetingSystem.handleInput(input);
	handleKeyboard(input);
}

void PlayState::frameUpdate(float delta) {
	camera.setLocked(villagerSelectionSystem.isDragging());
	camera.frameUpdate(delta);
	villagerRenderingSystem.frameUpdate(delta);
}

void PlayState::fixedUpdate(float fixedDelta) {
	villagerMovementSystem.fixedUpdate(fixedDelta);
}

void PlayState::render() {
	villagerRenderingSystem.render();
	villagerSelectionSystem.render();
}

void PlayState::updateWindowSize(glm::vec2 windowSize) {
	camera.updateWindowSize(windowSize);
}

void PlayState::handleKeyboard(const InputState& input) {
	if (input.keyWasPressed(Keyboard::ESCAPE)) {
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}
}
