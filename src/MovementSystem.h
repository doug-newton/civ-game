#ifndef MOVEMENT_SYSTEM_H
#define MOVEMENT_SYSTEM_H

#include <vector>
#include "World.h"
#include "VillagerComponents.h"

class MovementSystem {

	public:
		MovementSystem(World& world);

		void fixedUpdate(float delta);

	private:

		int calculateDirection(glm::vec3 normal);

		World& world;

};

#endif
