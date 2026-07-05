#ifndef CONSTRAINT_H
#define CONSTRAINT_H

class LayoutRect;

enum class Constrain {
	WIDTH_MIN_FRACTION,
	WIDTH_MIN_PIXELS,
	WIDTH_MIN_MARGIN_FRACTION,
	WIDTH_MAX_FRACTION,
	WIDTH_MAX_PIXELS,
	WIDTH_MAX_MARGIN_FRACTION,
	WIDTH_EXACT_FRACTION,
	WIDTH_EXACT_PIXELS,
	WIDTH_EXACT_MARGIN_FRACTION,
	HEIGHT_MIN_FRACTION,
	HEIGHT_MIN_PIXELS,
	HEIGHT_MIN_MARGIN_FRACTION,
	HEIGHT_MAX_FRACTION,
	HEIGHT_MAX_PIXELS,
	HEIGHT_MAX_MARGIN_FRACTION,
	HEIGHT_EXACT_FRACTION,
	HEIGHT_EXACT_PIXELS,
	HEIGHT_EXACT_MARGIN_FRACTION,
	WIDTH_HEIGHT_MIN_FRACTION,
	WIDTH_HEIGHT_MIN_PIXELS,
	WIDTH_HEIGHT_MIN_MARGIN_FRACTION,
	WIDTH_HEIGHT_MAX_FRACTION,
	WIDTH_HEIGHT_MAX_PIXELS,
	WIDTH_HEIGHT_MAX_MARGIN_FRACTION,
	WIDTH_HEIGHT_EXACT_FRACTION,
	WIDTH_HEIGHT_EXACT_PIXELS,
	WIDTH_HEIGHT_EXACT_MARGIN_FRACTION
};

enum class ConstraintDim {
	WIDTH,
	HEIGHT,
	WIDTH_HEIGHT,
	NONE
};

enum class ConstraintMethod {
	MIN,
	MAX,
	EXACT,
	NONE
};

enum class ConstraintUnit {
	FRACTION,
	PIXELS,
	MARGIN_FRACTION,
	NONE
};

class Constraint {

	public:
		Constraint(
			LayoutRect *parent,
			LayoutRect *child,
			Constrain constrain,
			float factor
		);

		void apply();

	private:

		float calculateTarget(float reference);
		void constrain(float& current, float reference);

		ConstraintDim getDim(Constrain constraintType);
		ConstraintMethod getMethod(Constrain constraintType);
		ConstraintUnit getFactorType(Constrain constraintType);

		LayoutRect *parent;
		LayoutRect *child;

		ConstraintDim dim;
		ConstraintMethod method;
		ConstraintUnit factorType;
		float factor;
};

#endif
