#ifndef VILLAGER_TARGETING_SYSTEM_H
#define VILLAGER_TARGETING_SYSTEM_H

#include "Villager.h"
#include <vector>

class VillagerTargetingSystem {

	public:
		void onClick(
			std::vector<Villager>& villagers,
			int button,
			int action,
			int mods,
			float x,
			float y
		);

};

#endif
