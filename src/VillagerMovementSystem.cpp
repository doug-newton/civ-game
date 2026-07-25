#include "VillagerMovementSystem.h"

void VillagerMovementSystem::updatePositions(std::vector<Villager>& villagers, float delta) {
	for (Villager& villager: villagers) {
		villager.position += villager.velocity * delta;
	}
}
