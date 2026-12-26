#ifndef VILLAGER_COMPONENTS_H
#define VILLAGER_COMPONENTS_H

#include <glm/vec3.hpp>

struct Transform {
	glm::vec3 position { 0.0f, 0.0f, 0.0f };
	glm::vec3 size { 32.0f, 32.0f, 1.0f };
};

struct TargetedMover {
	glm::vec3 velocity { 0.0f, 0.0f, 0.0f };
	bool moving { false };
	bool aimed { false };
	float speed { 32.0f };
	glm::vec3 target { 0.0f, 0.0f, 0.0f };
};

struct AnimatedSprite {
	int direction { 0 };
	int animation { 0 };
	int frame { 0 };
};

struct Selector {
	bool selected { false };
};

#endif
