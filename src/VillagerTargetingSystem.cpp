#include "VillagerTargetingSystem.h"
#include <cstddef>

VillagerTargetingSystem::VillagerTargetingSystem(VillagerPool& villagerPool, World& world, const Camera& camera)
	:
		villagerPool(villagerPool),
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

	for (std::size_t i = 0; i < world.selectors.size(); ++ i) {
		Selector *selector = world.selectors.componentAt(i);
		
		ecs::EntityId owner = world.selectors.ownerAt(i);
		Transform *transform = world.transforms.get(owner);

		if (transform == nullptr) {
			continue;
		}

		if (selector->selected) {
			num_selected ++;
			average_start_pos += transform->position;
		}
	}

	if (num_selected == 0) {
		return;
	}

	average_start_pos /= num_selected;

	for (std::size_t i = 0; i < world.selectors.size(); ++ i) {
		Selector *selector = world.selectors.componentAt(i);

		ecs::EntityId owner = world.selectors.ownerAt(i);
		Transform *transform = world.transforms.get(owner);
		TargetedMover *mover = world.movers.get(owner);

		if (transform == nullptr || mover == nullptr) {
			continue;
		}

		if (selector->selected) {

			mover->moving = true;
			mover->aimed = false;

			mover->target = transform->position - average_start_pos + glm::vec3(world_pos.x, world_pos.y, 0.0f);
		}
	}

}
