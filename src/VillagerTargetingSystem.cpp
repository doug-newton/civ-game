#include "VillagerTargetingSystem.h"
#include <cstddef>
#include "ecs/EntityId.h"
#include "ecs/View.h"

VillagerTargetingSystem::VillagerTargetingSystem(World& world, const Camera& camera)
	:
		world(world),
		camera(camera)
{
}

void VillagerTargetingSystem::handleInput(const InputState& input) {
	handleMouseButton(input);
}

void VillagerTargetingSystem::handleMouseButton(const InputState& input) {
	if (!input.mouseWasReleased(Mouse::RIGHT)) {
		return;
	}

	glm::vec2 world_pos = camera.getWorldPosition(input.getMousePosition());

	int num_selected = 0;
	glm::vec3 average_start_pos(0.0f);

	ecs::View(world.selectors, world.transforms)
	.forEach([&](ecs::EntityId, Selector& selector, Transform& transform) {
		if (selector.selected) {
			num_selected ++;
			average_start_pos += transform.position;
		}
	});

	if (num_selected == 0) {
		return;
	}

	average_start_pos /= num_selected;

	ecs::View(world.selectors, world.movers, world.transforms)
	.forEach([&](ecs::EntityId, Selector& selector, TargetedMover& mover, Transform& transform) {
		if (selector.selected) {
			mover.moving = true;
			mover.aimed = false;

			mover.target = transform.position - average_start_pos + glm::vec3(world_pos.x, world_pos.y, 0.0f);
		}
	});

}
