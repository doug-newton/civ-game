#ifndef WORLD_H
#define WORLD_H

#include "ecs/EntityId.h"
#include "ecs/EntityRegistry.h"
#include "ecs/ComponentStore.h"

#include "VillagerComponents.h"

#include <cstdint>
#include <cstddef>

class World {

	private:

		ecs::EntityRegistry registry;

	public:

		World(std::size_t maxEntities);
		World() = delete;

		ecs::EntityId create();
		void destroy(ecs::EntityId id);
		bool isAlive(ecs::EntityId id) const;

		ecs::ComponentStore<Transform> transforms;
		ecs::ComponentStore<TargetedMover> movers;
		ecs::ComponentStore<AnimatedSprite> sprites;
		ecs::ComponentStore<Selector> selectors;
};

#endif
