#include "EntityRegistry.h"

namespace ecs {

	EntityRegistry::EntityRegistry(std::size_t maxEntities)
		:
			generations(maxEntities, 1)
	{
		freeSlots.reserve(maxEntities);

		for (std::uint32_t i = 0; i < maxEntities; ++ i) {
			freeSlots.push_back(maxEntities - i - 1);
		}
	}

	EntityId EntityRegistry::create() {
		if (freeSlots.empty()) {
			return EntityId();
		}

		std::uint32_t index = freeSlots.back();
		std::uint32_t generation = generations[index];

		freeSlots.pop_back();

		return {
			index,
				generation
		};
	}

	void EntityRegistry::destroy(EntityId id) {
		if (!isAlive(id)) {
			return;
		}

		generations[id.index] += 1;
		freeSlots.push_back(id.index);
	}

	bool EntityRegistry::isAlive(EntityId id) const {
		return id.generation == generations[id.index];
	}

}
