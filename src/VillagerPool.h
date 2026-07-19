#ifndef VILLAGER_POOL_H
#define VILLAGER_POOL_H

#include "Villager.h"
#include <vector>

class VillagerPool {
	public:
		VillagerPool(int numVillagers);
		std::vector<Villager>& getVillagers();
	private:
		std::vector<Villager> villagers;
};

#endif
