#ifndef ECS_ENTITY_ID_H
#define ECS_ENTITY_ID_H

#include <cstdint>
#include <cstddef>

namespace ecs {

	struct EntityId {
		std::uint32_t index { 0 };
		std::uint32_t generation { 0 };
		bool isBlank() const;
	};

}

#endif
