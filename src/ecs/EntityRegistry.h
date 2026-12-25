#ifndef ECS_ENTITY_REGISTRY_H
#define ECS_ENTITY_REGISTRY_H

#include "EntityId.h"
#include <vector>
#include <cstdint>
#include <cstddef>

namespace ecs {

	class EntityRegistry {

		public:

			EntityRegistry(std::size_t maxEntities);
			EntityRegistry() = delete;

			EntityId create();
			void destroy(EntityId id);
			bool isAlive(EntityId id) const;

		private:
			std::vector<std::uint32_t> generations;
			std::vector<std::uint32_t> freeSlots;
	};

}
#endif
