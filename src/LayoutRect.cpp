#include "LayoutRect.h"

void LayoutRect::recalculateChildren() {
	for (auto it = attachments.begin(); it != attachments.end(); ++it) {
		(*it).arrange();
	}
}

void LayoutRect::setSize(float x, float y) {
	size.x = x;
	size.y = y;
	recalculateChildren();
}

void LayoutRect::setPosition(float x, float y) {
	position.x = x;
	position.y = y;
	recalculateChildren();
}

glm::vec2 LayoutRect::getPosition() {
	return position;
}

glm::vec2 LayoutRect::getSize() {
	return size;
}

void LayoutRect::addChildAttachment(
	AlignmentType parentXAlignment,
	AlignmentType parentYAlignment,
	LayoutRect *childRect,
	AlignmentType childXAlignment,
	AlignmentType childYAlignment
)
{
	attachments.emplace_back(
		this,
		parentXAlignment,
		parentYAlignment,
		childRect,
		childXAlignment,
		childYAlignment
	);
}
