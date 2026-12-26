#ifndef VILLAGER_H
#define VILLAGER_H

#include <glm/glm.hpp>

struct Villager {
	glm::vec3 position;
	glm::vec3 size { 32.0f, 32.0f, 1.0f };
	glm::vec3 velocity { 0.0f, 0.0f, 0.0f };
	bool selected { false };

	bool moving { false };
	bool aimed { false };
	float speed { 32.0f };
	glm::vec3 target { 0.0f, 0.0f, 0.0f };

	int direction { 0 };
	int animation { 0 };
	int frame { 0 };
};

#endif
