#include "EntityId.h"

namespace ecs {

	bool EntityId::isBlank() const {
		return generation == 0;
	}

}
