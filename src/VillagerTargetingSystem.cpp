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

	for (Villager& villager: villagers) {
		if (villager.selected) {
			villager.moving = true;
			villager.aimed = false;

			villager.target.x = x;
			villager.target.y = y;
		}
	}

}
