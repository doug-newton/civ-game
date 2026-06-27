#include "RelativePoint.h"
#include "LayoutRect.h"

RelativePoint::RelativePoint(
		LayoutRect *rect,
		AlignmentType xAlignment,
		AlignmentType yAlignment
)
	:
		rect(rect),
		xAlignment(xAlignment),
		yAlignment(yAlignment)
{
}

glm::vec2 RelativePoint::getAbsolute() {
	glm::vec2 result(0.0f, 0.0f);

	switch (xAlignment) {
		case AlignmentType::LEFT: result.x = getLeft(); break;
		case AlignmentType::RIGHT: result.x = getRight(); break;
		case AlignmentType::CENTER: result.x = rect->getPosition().x; break;
		default: break;
	}

	switch (yAlignment) {
		case AlignmentType::TOP: result.y = getTop(); break;
		case AlignmentType::BOTTOM: result.y = getBottom(); break;
		case AlignmentType::CENTER: result.y = rect->getPosition().y; break;
		default: break;
	}

	return result;
}

glm::vec2 RelativePoint::getRelative() {
	glm::vec2 result(0.0f, 0.0f);

	switch (xAlignment) {
		case AlignmentType::LEFT: result.x = toLeft(); break;
		case AlignmentType::RIGHT: result.x = toRight(); break;
		default: break;
	}

	switch (yAlignment) {
		case AlignmentType::TOP: result.y = toTop(); break;
		case AlignmentType::BOTTOM: result.y = toBottom(); break;
		default: break;
	}

	return result;
}

float RelativePoint::toLeft() {
	return 0 - rect->getSize().x / 2;
}

float RelativePoint::toRight() {
	return 0 + rect->getSize().x / 2;
}

float RelativePoint::toTop() {
	return 0 - rect->getSize().y / 2;
}

float RelativePoint::toBottom() {
	return 0 + rect->getSize().y / 2;
}

float RelativePoint::getLeft() {
	return rect->getPosition().x - rect->getSize().x / 2;
}

float RelativePoint::getRight() {
	return rect->getPosition().x + rect->getSize().x / 2;
}

float RelativePoint::getTop() {
	return rect->getPosition().y - rect->getSize().y / 2;
}

float RelativePoint::getBottom() {
	return rect->getPosition().y + rect->getSize().y / 2;
}
