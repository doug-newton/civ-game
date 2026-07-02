#include "Constraint.h"
#include "LayoutRect.h"

Constraint::Constraint(
	LayoutRect *parent,
	LayoutRect *child,
	ConstraintDim dim,
	ConstraintMethod method,
	ConstraintFactorType factorType,
	float factor
)
	:
		parent(parent),
		child(child),
		dim(dim),
		method(method),
		factorType(factorType),
		factor(factor)
{
}

void Constraint::apply() {
	glm::vec2 childSize = child->getSize();
	glm::vec2 parentSize = parent->getSize();

	switch (dim) {
		case ConstraintDim::WIDTH:
			constrain(childSize.x, parentSize.x);
			break;
		case ConstraintDim::HEIGHT:
			constrain(childSize.y, parentSize.y);
			break;
		case ConstraintDim::WIDTH_HEIGHT:
			constrain(childSize.x, parentSize.x);
			constrain(childSize.y, parentSize.y);
			break;
		default:
			break;
	}

	child->setSize(childSize.x, childSize.y);
}

void Constraint::constrain(float& current, float reference) {
	float target = reference;

	if (factorType == ConstraintFactorType::FRACTION) {
		target = reference * factor;
	}
	else if (factorType == ConstraintFactorType::PIXELS) {
		target = reference + factor;
	}

	if (method == ConstraintMethod::EXACT) {
		current = target;
	}
	else if (method == ConstraintMethod::MIN && current < target) {
		current = target;
	}
	else if (method == ConstraintMethod::MAX && current > target) {
		current = target;
	}
}
