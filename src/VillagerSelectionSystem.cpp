#include "VillagerSelectionSystem.h"
#include "glad_and_glfw.h"

void VillagerSelectionSystem::onClick(
		std::vector<Villager>& villagers,
		int button,
		int action,
		int mods,
		float x,
		float y
) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {

		bool shiftClick = (mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT;
		bool ctrlClick = (mods & GLFW_MOD_CONTROL) == GLFW_MOD_CONTROL;

		float left;
		float right;
		float top;
		float bottom;

		for (Villager& villager: villagers) {
			left = villager.position.x - villager.size.x/2;
			right = villager.position.x + villager.size.x/2;
			top = villager.position.y - villager.size.y/2;
			bottom = villager.position.y + villager.size.y/2;

			//	if no mods, then update to false (false && selected = false)
			//	if mods, then leave it unchanged (true && selected = selected)
			villager.selected = (shiftClick || ctrlClick) && villager.selected;

			if (x < left) continue;
			if (x > right) continue;
			if (y < top) continue;
			if (y > bottom) continue;

			//	if shift or no mods, then select
			//	if ctrl, then deselect
			villager.selected = !ctrlClick;
		}
	}
}
