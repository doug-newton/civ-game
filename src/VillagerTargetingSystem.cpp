#include "VillagerTargetingSystem.h"
#include "glad_and_glfw.h"

void VillagerTargetingSystem::onClick(
		std::vector<Villager>& villagers,
		const InputState& input,
		glm::vec2 world_pos
) {
	if (!input.mouseWasReleased(Mouse::RIGHT)) {
		return;
	}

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
