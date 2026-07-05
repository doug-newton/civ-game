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
			constrain(childSize.x, calculateTarget(parentSize.x));
			break;
		case ConstraintDim::HEIGHT:
			constrain(childSize.y, calculateTarget(parentSize.y));
			break;
		case ConstraintDim::WIDTH_HEIGHT:
			constrain(childSize.x, calculateTarget(parentSize.x));
			constrain(childSize.y, calculateTarget(parentSize.y));
			break;
		default:
			break;
	}

	child->setSize(childSize.x, childSize.y);
}

float Constraint::calculateTarget(float reference) {
	if (factorType == ConstraintFactorType::FRACTION) {
		return reference * factor;
	}
	else if (factorType == ConstraintFactorType::PIXELS) {
		return reference + factor;
	}
	else if (factorType == ConstraintFactorType::MARGIN_FRACTION) {
		return reference / (1 - factor);
	}

	return reference;
}

void Constraint::constrain(float& current, float target) {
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
