#include "VillagerMovementSystem.h"
#include <glm/glm.hpp>

void VillagerMovementSystem::updatePositions(std::vector<Villager>& villagers, float delta) {

	for (Villager& villager: villagers) {

		if (!villager.moving) {
			continue;
		}

		glm::vec3 diff = villager.target - villager.position;
		glm::vec3 abs_diff = glm::abs(diff);

		float speed_delta = villager.speed * delta;

		bool moving_x = true;
		bool moving_y = true;

		if (abs_diff.x == 0.0f) {
			moving_x = false;
		}
		else if (abs_diff.x < speed_delta) {
			villager.position.x = villager.target.x;
		}
		else {
			if (diff.x > 0) {
				villager.position.x += speed_delta;
			}
			else if (diff.x < 0) {
				villager.position.x -= speed_delta;
			}
		}

		if (abs_diff.y == 0.0f) {
			moving_y = false;
		}
		else if (abs_diff.y < speed_delta) {
			villager.position.y = villager.target.y;
		}
		else {
			if (diff.y > 0) {
				villager.position.y += speed_delta;
			}
			else if (diff.y < 0) {
				villager.position.y -= speed_delta;
			}
		}

		villager.moving = moving_x || moving_y;

	}

}
