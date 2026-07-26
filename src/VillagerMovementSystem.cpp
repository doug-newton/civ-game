#include "VillagerMovementSystem.h"
#include <glm/glm.hpp>

void VillagerMovementSystem::updatePositions(std::vector<Villager>& villagers, float delta) {

	for (Villager& villager: villagers) {

		if (!villager.moving) {
			continue;
		}

		if (villager.target == villager.position) {
			villager.moving = false;
			continue;
		}

		glm::vec3 diff_1 = villager.target - villager.position;

		if (!villager.aimed) {
			villager.velocity = glm::normalize(diff_1) * villager.speed;
			villager.aimed = true;
		}

		villager.position += villager.velocity * delta;

		glm::vec3 diff_2 = villager.target - villager.position;

		//	Check whether the signs of the differences on each axis have changed.
		//	If they've changed, then we've overstepped the target, so snap to
		//	the target axis and stop moving in that axis to prevent twitching.

		if (diff_1.x * diff_2.x <= 0.0f) {
			villager.position.x = villager.target.x;
			villager.velocity.x = 0.0f;
		}

		if (diff_1.y * diff_2.y <= 0.0f) {
			villager.position.y = villager.target.y;
			villager.velocity.y = 0.0f;
		}

	}

}
