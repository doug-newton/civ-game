#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include "Villager.h"
#include <vector>

class RenderSystem {
	public:
		void update(std::vector<Villager>& villagers);
};

#endif
