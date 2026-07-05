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

	applyParentAlignments();
	applyAlignments();

	if (user != nullptr) {
		user->onLayoutSetPosition(position.x, position.y);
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

	applyParentAlignments();
	applyParentConstraints();
	applyAlignments();
	applyConstraints();

	if (user != nullptr) {
		user->onLayoutSetSize(size.x, size.y);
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

	Alignment *alignment = &alignments[alignments.size() - 1];
	childRect->addParentAlignment(alignment);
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

	Constraint *constraint = &constraints[constraints.size() - 1];
	child->addParentConstraint(constraint);
}

void LayoutRect::applyConstraints() {
	for (auto it = constraints.begin(); it != constraints.end(); ++it) {
		(*it).apply();
	}
}

void LayoutRect::deleteConstraints() {
	constraints.clear();
}

void LayoutRect::addParentAlignment(Alignment *alignment) {
	parentAlignments.push_back(alignment);
}

void LayoutRect::addParentConstraint(Constraint *constraint) {
	parentConstraints.push_back(constraint);
}

void LayoutRect::applyParentAlignments() {
	for (auto it = parentAlignments.begin(); it != parentAlignments.end(); ++it) {
		(*it)->apply();
	}
}

void LayoutRect::applyParentConstraints() {
	for (auto it = parentConstraints.begin(); it != parentConstraints.end(); ++it) {
		(*it)->apply();
	}
}
