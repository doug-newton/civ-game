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

		int vx = rand() % 3 - 1;
		int vy = rand() % 3 - 1;

		villager.velocity.x = vx * 15.0f;
		villager.velocity.y = vy * 15.0f;
	}
}

std::vector<Villager>& VillagerPool::getVillagers() {
	return villagers;
}

