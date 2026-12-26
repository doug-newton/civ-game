#include "VillagerMovementSystem.h"
#include <glm/glm.hpp>

VillagerMovementSystem::VillagerMovementSystem(VillagerPool& villagerPool, World& world)
	:
		villagerPool(villagerPool),
		world(world)
{
}

void VillagerMovementSystem::fixedUpdate(float fixedDelta) {

	for (Villager& villager: villagerPool.getVillagers()) {

		if (!villager.moving) {
			continue;
		}

		if (villager.target == villager.position) {
			villager.moving = false;
			villager.animation = 0; // idle
			continue;
		}

		glm::vec3 diff_1 = villager.target - villager.position;

		if (!villager.aimed) {
			glm::vec3 normal = glm::normalize(diff_1);

			villager.velocity = normal * villager.speed;
			villager.direction = calculateDirection(normal);

			villager.animation = 1; // walking
			villager.aimed = true;
		}

		villager.position += villager.velocity * fixedDelta;

		glm::vec3 diff_2 = villager.target - villager.position;

		//	Check whether the signs of the differences on each axis have changed.
		//	If they've changed, then we've overstepped the target, so snap to
		//	the target coord and stop moving in that axis to prevent twitching.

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

int VillagerMovementSystem::calculateDirection(glm::vec3 normal) {
	int direction = 0;

	glm::vec3 abs_norm = glm::abs(normal);

	/*
	 * Sine values of midpoints between 22.5 deg increments from 0 to 90 in quadrant 1.
	 *
	 * The directions start at 90 deg = direction 0, 67.5 deg = direction 1, etc.
	 */

	if (abs_norm.y < 0.195f) {		//	sine of 11.25 deg
		direction = 4;
	}
	else if (abs_norm.y < 0.556f) {	//	sine of 33.75 deg
		direction = 3;
	}
	else if (abs_norm.y < 0.831f) { //	sine of 56.25 deg
		direction = 2;
	}
	else if (abs_norm.y < 0.981f) {	//	sine of 78.75 deg
		direction = 1;
	}
	else {
		direction = 0;		//	we're between 78.75 deg and 90 deg (facing directly up)
	}

	/*
	 * Flip into different quadrants based on x/y sign and the direction numbering scheme described.
	 */

	//	Y-axis flip
	//	Subtracting from 8 flips from Q1 to Q4.
	if (normal.y > 0.0f) {
		direction = 8 - direction;
	}
	//	X-axis flip
	//	Subtracting from 16 flips from Q1 to Q2, or from Q4 to Q3.
	if (normal.x < 0.0f) {
		direction = (16 - direction) % 16;
	}

	return direction;
}
