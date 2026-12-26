#include "World.h"

World::World(std::size_t maxEntities)
	:
		registry(maxEntities),
		transforms(maxEntities),
		movers(maxEntities),
		sprites(maxEntities),
		selectors(maxEntities)
{
}

ecs::EntityId World::create() {
	return registry.create();
}

void World::destroy(ecs::EntityId id) {
	registry.destroy(id);
	transforms.remove(id);
	movers.remove(id);
	sprites.remove(id);
	selectors.remove(id);
}

bool World::isAlive(ecs::EntityId id) const {
	return registry.isAlive(id);
}
