#ifndef VILLAGER_MOVEMENT_SYSTEM_H
#define VILLAGER_MOVEMENT_SYSTEM_H

#include <vector>
#include "Villager.h"

class VillagerMovementSystem {

	public:
		void updatePositions(std::vector<Villager>& villagers, float delta);

};

#endif
