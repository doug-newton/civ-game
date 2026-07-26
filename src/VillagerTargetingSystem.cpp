#include "VillagerTargetingSystem.h"
#include "glad_and_glfw.h"

void VillagerTargetingSystem::onClick(
		std::vector<Villager>& villagers,
		int button,
		int action,
		int mods,
		float x,
		float y
) {
	if (button != GLFW_MOUSE_BUTTON_RIGHT || action != GLFW_RELEASE) {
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

			villager.target = villager.position - average_start_pos + glm::vec3(x, y, 0.0f);
		}

	}

}
