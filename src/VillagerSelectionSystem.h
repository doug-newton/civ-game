#ifndef VILLAGER_SELECTION_SYSTEM_H
#define VILLAGER_SELECTION_SYSTEM_H

#include "Villager.h"
#include <vector>

class VillagerSelectionSystem {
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
