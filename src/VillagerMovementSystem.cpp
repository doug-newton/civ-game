#include "VillagerMovementSystem.h"
#include <glm/glm.hpp>
#include <cstddef>

VillagerMovementSystem::VillagerMovementSystem(VillagerPool& villagerPool, World& world)
	:
		villagerPool(villagerPool),
		world(world)
{
}

void VillagerMovementSystem::fixedUpdate(float fixedDelta) {

	for (std::size_t i = 0; i < world.movers.size(); ++ i) {
		TargetedMover *mover = world.movers.componentAt(i);

		if (!mover->moving) {
			continue;
		}

		ecs::EntityId owner = world.movers.ownerAt(i);
		Transform *transform = world.transforms.get(owner);
		AnimatedSprite *sprite = world.sprites.get(owner);

		if (transform == nullptr || sprite == nullptr) {
			continue;
		}

		if (mover->target == transform->position) {
			mover->moving = false;
			sprite->animation = 0; // idle
			continue;
		}

		glm::vec3 diff_1 = mover->target - transform->position;

		if (!mover->aimed) {
			glm::vec3 normal = glm::normalize(diff_1);

			mover->velocity = normal * mover->speed;
			mover->aimed = true;

			sprite->direction = calculateDirection(normal);
			sprite->animation = 1; // walking
		}

		transform->position += mover->velocity * fixedDelta;

		glm::vec3 diff_2 = mover->target - transform->position;

		//	Check whether the signs of the differences on each axis have changed.
		//	If they've changed, then we've overstepped the target, so snap to
		//	the target coord and stop moving in that axis to prevent twitching.

		if (diff_1.x * diff_2.x <= 0.0f) {
			transform->position.x = mover->target.x;
			mover->velocity.x = 0.0f;
		}

		if (diff_1.y * diff_2.y <= 0.0f) {
			transform->position.y = mover->target.y;
			mover->velocity.y = 0.0f;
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
