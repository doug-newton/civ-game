#ifndef RELATIVE_POINT_H
#define RELATIVE_POINT_H

#include <glm/glm.hpp>

class LayoutRect;

enum class AlignmentType {
	NONE,
	CENTER,
	LEFT,
	RIGHT,
	TOP,
	BOTTOM
};

class RelativePoint {

	public:
		RelativePoint(LayoutRect *rect, AlignmentType xAlignment, AlignmentType yAlignment);

		glm::vec2 getAbsolute();
		glm::vec2 getRelative();

	private:
		LayoutRect *rect;

		AlignmentType xAlignment;
		AlignmentType yAlignment;

		float toLeft();
		float toRight();
		float toTop();
		float toBottom();

		float getLeft();
		float getRight();
		float getTop();
		float getBottom();
};

#endif
