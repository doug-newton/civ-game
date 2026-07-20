#ifndef VILLAGER_H
#define VILLAGER_H

#include <glm/glm.hpp>

struct Villager {
	glm::vec3 position;
	glm::vec3 size { 16.0f, 32.0f, 1.0f };
	bool selected { false };
};

#endif
