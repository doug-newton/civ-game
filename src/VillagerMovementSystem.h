#ifndef VILLAGER_MOVEMENT_SYSTEM_H
#define VILLAGER_MOVEMENT_SYSTEM_H

#include <vector>
#include "World.h"
#include "VillagerComponents.h"

class VillagerMovementSystem {

	public:
		VillagerMovementSystem(World& world);

		void fixedUpdate(float delta);

	private:

		int calculateDirection(glm::vec3 normal);

		World& world;

};

#endif
