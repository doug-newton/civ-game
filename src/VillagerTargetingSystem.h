#ifndef VILLAGER_TARGETING_SYSTEM_H
#define VILLAGER_TARGETING_SYSTEM_H

#include "VillagerPool.h"
#include "World.h"
#include "InputState.h"
#include "Camera.h"

class VillagerTargetingSystem {

	public:
		VillagerTargetingSystem(VillagerPool& villagerPool, World& world, const Camera& camera);

		void handleInput(const InputState& input);

	private:

		void handleMouseButton(const InputState& input);

		VillagerPool& villagerPool;
		World& world;
		const Camera& camera;

};

#endif
