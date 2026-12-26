#ifndef VILLAGER_MOVEMENT_SYSTEM_H
#define VILLAGER_MOVEMENT_SYSTEM_H

#include <vector>
#include "Villager.h"
#include "VillagerPool.h"
#include "World.h"
#include "VillagerComponents.h"

class VillagerMovementSystem {

	public:
		VillagerMovementSystem(VillagerPool& villagerPool, World& world);

		void fixedUpdate(float delta);

	private:

		int calculateDirection(glm::vec3 normal);

		VillagerPool& villagerPool;
		World& world;

};

#endif
