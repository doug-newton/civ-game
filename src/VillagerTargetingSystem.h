#ifndef VILLAGER_TARGETING_SYSTEM_H
#define VILLAGER_TARGETING_SYSTEM_H

#include "World.h"
#include "InputState.h"
#include "Camera.h"

class VillagerTargetingSystem {

	public:
		VillagerTargetingSystem(World& world, const Camera& camera);

		void handleInput(const InputState& input);

	private:

		void handleMouseButton(const InputState& input);

		World& world;
		const Camera& camera;

};

#endif
