#include "MovementSystem.h"

MovementSystem::update(std::vector<Villager>& villagers) {
	for (auto it = villagers.begin(); it != villagers.end(); ++it) {
		Villager& villager = (*it);
		villager.position += villager.velocity;
	}
}
