#ifndef MOVEMENT_SYSTEM_H
#define MOVEMENT_SYSTEM_H

#include "Villager.h"
#include <vector>

class MovementSystem {
	public:
		void update(std::vector<Villager>& villagers);
};

#endif
