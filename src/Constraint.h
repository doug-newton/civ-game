#ifndef CONSTRAINT_H
#define CONSTRAINT_H

#include <glm/glm.hpp>

class LayoutRect;

enum class ConstraintDim {
	WIDTH,
	HEIGHT,
	WIDTH_HEIGHT
};

enum class ConstraintMethod {
	MIN,
	MAX,
	EXACT
};

enum class ConstraintFactorType {
	FRACTION,
	PIXELS,
	MARGIN_FRACTION
};

class Constraint {

	public:
		Constraint(
			LayoutRect *parent,
			LayoutRect *child,
			ConstraintDim dim,
			ConstraintMethod method,
			ConstraintFactorType factorType,
			float factor
		);

		void apply();

	private:

		float calculateTarget(float reference);
		void constrain(float& current, float reference);

		LayoutRect *parent;
		LayoutRect *child;
		ConstraintDim dim;
		ConstraintMethod method;
		ConstraintFactorType factorType;
		float factor;
};

#endif
