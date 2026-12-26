#include "PlayState.h"
#include <cstdlib>
#include <ctime>

PlayState::PlayState(Game *game)
	:
		GameState(game),
		world(MAX_ENTITIES),
		villagerMovementSystem(world),
		villagerRenderingSystem(world, camera),
		villagerSelectionSystem(world, camera),
		villagerTargetingSystem(world, camera)
{
	initVillagers(10);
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

void PlayState::initVillagers(std::size_t numVillagers) {
	srand(time(0));

	for (std::size_t i = 0; i < numVillagers; ++ i) {

		ecs::EntityId id = world.create();

		Transform transform;
		TargetedMover mover;
		AnimatedSprite sprite;
		Selector selector;

		int rx = rand() % 10 - 5;
		int ry = rand() % 10 - 5;

		transform.position.x = rx * transform.size.x;
		transform.position.y = ry * transform.size.y;

		world.transforms.add(id, transform);
		world.movers.add(id, mover);
		world.sprites.add(id, sprite);
		world.selectors.add(id, selector);
	}
}
