#include "VillagerPool.h"
#include <cstdlib>
#include <ctime>

VillagerPool::VillagerPool(int numVillagers)
	:
		villagers(numVillagers)
{
	srand(time(0));

	for (Villager& villager: villagers) {
		int rx = rand() % 10 - 5;
		int ry = rand() % 10 - 5;

		villager.position.x = rx * villager.size.x;
		villager.position.y = ry * villager.size.y;
	}
}

std::vector<Villager>& VillagerPool::getVillagers() {
	return villagers;
}

