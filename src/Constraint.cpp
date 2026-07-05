#include "Constraint.h"
#include "LayoutRect.h"
#include <glm/glm.hpp>

Constraint::Constraint(
	LayoutRect *parent,
	LayoutRect *child,
	Constrain constraintType,
	float factor
)
	:
		parent(parent),
		child(child),
		dim(getDim(constraintType)),
		method(getMethod(constraintType)),
		factorType(getFactorType(constraintType)),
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
	if (factorType == ConstraintUnit::FRACTION) {
		return reference * factor;
	}
	else if (factorType == ConstraintUnit::PIXELS) {
		return reference + factor;
	}
	else if (factorType == ConstraintUnit::MARGIN_FRACTION) {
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

ConstraintDim Constraint::getDim(Constrain constraintType) {
	switch (constraintType) {
		case Constrain::WIDTH_MIN_FRACTION:
		case Constrain::WIDTH_MIN_PIXELS:
		case Constrain::WIDTH_MIN_MARGIN_FRACTION:
		case Constrain::WIDTH_MAX_FRACTION:
		case Constrain::WIDTH_MAX_PIXELS:
		case Constrain::WIDTH_MAX_MARGIN_FRACTION:
		case Constrain::WIDTH_EXACT_FRACTION:
		case Constrain::WIDTH_EXACT_PIXELS:
		case Constrain::WIDTH_EXACT_MARGIN_FRACTION:
			return ConstraintDim::WIDTH;

		case Constrain::HEIGHT_MIN_FRACTION:
		case Constrain::HEIGHT_MIN_PIXELS:
		case Constrain::HEIGHT_MIN_MARGIN_FRACTION:
		case Constrain::HEIGHT_MAX_FRACTION:
		case Constrain::HEIGHT_MAX_PIXELS:
		case Constrain::HEIGHT_MAX_MARGIN_FRACTION:
		case Constrain::HEIGHT_EXACT_FRACTION:
		case Constrain::HEIGHT_EXACT_PIXELS:
		case Constrain::HEIGHT_EXACT_MARGIN_FRACTION:
			return ConstraintDim::HEIGHT;

		case Constrain::WIDTH_HEIGHT_MIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MIN_PIXELS:
		case Constrain::WIDTH_HEIGHT_MIN_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_PIXELS:
		case Constrain::WIDTH_HEIGHT_MAX_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_PIXELS:
		case Constrain::WIDTH_HEIGHT_EXACT_MARGIN_FRACTION:
			return ConstraintDim::WIDTH_HEIGHT;

		default:
			return ConstraintDim::NONE;
	}
}

ConstraintMethod Constraint::getMethod(Constrain constraintType) {
	switch (constraintType) {
		case Constrain::WIDTH_MIN_FRACTION:
		case Constrain::WIDTH_MIN_PIXELS:
		case Constrain::WIDTH_MIN_MARGIN_FRACTION:
		case Constrain::HEIGHT_MIN_FRACTION:
		case Constrain::HEIGHT_MIN_PIXELS:
		case Constrain::HEIGHT_MIN_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MIN_PIXELS:
		case Constrain::WIDTH_HEIGHT_MIN_MARGIN_FRACTION:
			return ConstraintMethod::MIN;

		case Constrain::WIDTH_MAX_FRACTION:
		case Constrain::WIDTH_MAX_PIXELS:
		case Constrain::WIDTH_MAX_MARGIN_FRACTION:
		case Constrain::HEIGHT_MAX_FRACTION:
		case Constrain::HEIGHT_MAX_PIXELS:
		case Constrain::HEIGHT_MAX_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_PIXELS:
		case Constrain::WIDTH_HEIGHT_MAX_MARGIN_FRACTION:
			return ConstraintMethod::MAX;

		case Constrain::WIDTH_EXACT_FRACTION:
		case Constrain::WIDTH_EXACT_PIXELS:
		case Constrain::WIDTH_EXACT_MARGIN_FRACTION:
		case Constrain::HEIGHT_EXACT_FRACTION:
		case Constrain::HEIGHT_EXACT_PIXELS:
		case Constrain::HEIGHT_EXACT_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_PIXELS:
		case Constrain::WIDTH_HEIGHT_EXACT_MARGIN_FRACTION:
			return ConstraintMethod::EXACT;

		default:
			return ConstraintMethod::NONE;
	}
}

ConstraintUnit Constraint::getFactorType(Constrain constraintType) {
	switch (constraintType) {
		case Constrain::WIDTH_MIN_FRACTION:
		case Constrain::WIDTH_MAX_FRACTION:
		case Constrain::WIDTH_EXACT_FRACTION:
		case Constrain::HEIGHT_MIN_FRACTION:
		case Constrain::HEIGHT_MAX_FRACTION:
		case Constrain::HEIGHT_EXACT_FRACTION:
		case Constrain::WIDTH_HEIGHT_MIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_FRACTION:
			return ConstraintUnit::FRACTION;

		case Constrain::WIDTH_MIN_PIXELS:
		case Constrain::WIDTH_MAX_PIXELS:
		case Constrain::WIDTH_EXACT_PIXELS:
		case Constrain::HEIGHT_MIN_PIXELS:
		case Constrain::HEIGHT_MAX_PIXELS:
		case Constrain::HEIGHT_EXACT_PIXELS:
		case Constrain::WIDTH_HEIGHT_MIN_PIXELS:
		case Constrain::WIDTH_HEIGHT_MAX_PIXELS:
		case Constrain::WIDTH_HEIGHT_EXACT_PIXELS:
			return ConstraintUnit::PIXELS;

		case Constrain::WIDTH_MIN_MARGIN_FRACTION:
		case Constrain::WIDTH_MAX_MARGIN_FRACTION:
		case Constrain::WIDTH_EXACT_MARGIN_FRACTION:
		case Constrain::HEIGHT_MIN_MARGIN_FRACTION:
		case Constrain::HEIGHT_MAX_MARGIN_FRACTION:
		case Constrain::HEIGHT_EXACT_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MIN_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_MAX_MARGIN_FRACTION:
		case Constrain::WIDTH_HEIGHT_EXACT_MARGIN_FRACTION:
			return ConstraintUnit::MARGIN_FRACTION;

		default:
			return ConstraintUnit::NONE;
	}
}
