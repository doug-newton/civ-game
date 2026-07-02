#include "LayoutRect.h"
#include "LayoutRectUser.h"

LayoutRect::LayoutRect()
	:
		position(0.0f, 0.0f),
		size(1.0f, 1.0f),
		user(nullptr)
{}

LayoutRect::LayoutRect(LayoutRectUser *user)
	:
		position(0.0f, 0.0f),
		size(1.0f, 1.0f),
		user(user)
{
}

LayoutRect::LayoutRect(LayoutRect&& other) noexcept
	:
		position(other.position),
		size(other.size)
{
}

LayoutRect& LayoutRect::operator=(LayoutRect&& other)
{
	if (this == &other) return *this;

	position = other.position;
	size = other.size;

	return *this;
}

void LayoutRect::setUser(LayoutRectUser *user) {
	this->user = user;
}

void LayoutRect::setPosition(float x, float y) {
	if (position.x == x && position.y == y) {
		return;
	}

	position.x = x;
	position.y = y;

	applyAlignments();

	if (user != nullptr) {
		user->onLayoutSetPosition(x, y);
	}
}

glm::vec2 LayoutRect::getPosition() {
	return position;
}

void LayoutRect::setSize(float x, float y) {
	if (size.x == x && size.y == y) {
		return;
	}

	size.x = x;
	size.y = y;

	applyAlignments();
	applyConstraints();

	if (user != nullptr) {
		user->onLayoutSetSize(x, y);
	}
}

glm::vec2 LayoutRect::getSize() {
	return size;
}

void LayoutRect::align(
	Align parentAlign,
	LayoutRect *childRect,
	Align childAlign
)
{
	alignments.emplace_back(
		this,
		parentAlign,
		childRect,
		childAlign
	);
}

void LayoutRect::applyAlignments() {
	for (auto it = alignments.begin(); it != alignments.end(); ++it) {
		(*it).apply();
	}
}

void LayoutRect::deleteAlignments() {
	alignments.clear();
}

void LayoutRect::constrain(
	LayoutRect *child,
	ConstraintDim dim,
	ConstraintMethod method,
	ConstraintFactorType factorType,
	float factor
) {
	constraints.emplace_back(
		this,
		child,
		dim,
		method,
		factorType,
		factor
	);
}

void LayoutRect::applyConstraints() {
	for (auto it = constraints.begin(); it != constraints.end(); ++it) {
		(*it).apply();
	}
}

void LayoutRect::deleteConstraints() {
	constraints.clear();
}
