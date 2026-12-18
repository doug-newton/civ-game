#ifndef VILLAGER_TARGETING_SYSTEM_H
#define VILLAGER_TARGETING_SYSTEM_H

#include "Villager.h"
#include <vector>
#include "InputState.h"

class VillagerTargetingSystem {

	public:
		void onClick(
			std::vector<Villager>& villagers,
			const InputState& input,
			glm::vec2 world_pos
		);

};

#endif
