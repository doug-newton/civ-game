#include "VillagerTargetingSystem.h"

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

	std::vector<Villager>& villagers = villagerPool.getVillagers();

	glm::vec2 world_pos = camera.getWorldPosition(input.getMousePosition());

	int num_selected = 0;
	glm::vec3 average_start_pos(0.0f);

	for (Villager& villager: villagers) {
		if (villager.selected) {
			num_selected ++;
			average_start_pos += villager.position;
		}
	}

	if (num_selected == 0) {
		return;
	}

	average_start_pos /= num_selected;

	for (Villager& villager: villagers) {

		if (villager.selected) {

			villager.moving = true;
			villager.aimed = false;

			villager.target = villager.position - average_start_pos + glm::vec3(world_pos.x, world_pos.y, 0.0f);
		}

	}

}
