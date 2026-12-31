#ifndef TARGETING_SYSTEM_H
#define TARGETING_SYSTEM_H

#include "World.h"
#include "InputState.h"
#include "Camera.h"

class TargetingSystem {

	public:
		TargetingSystem(World& world, const Camera& camera);

		void handleInput(const InputState& input);

	private:

		void handleMouseButton(const InputState& input);

		World& world;
		const Camera& camera;

};

#endif
