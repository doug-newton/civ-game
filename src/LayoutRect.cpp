#include "LayoutRect.h"

LayoutRect::LayoutRect()
	:
		position(0.0f, 0.0f, 0.0f),
		size(1.0f, 1.0f, 1.0f)
{}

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

void LayoutRect::rearrangeAttachments() {
	for (auto it = attachments.begin(); it != attachments.end(); ++it) {
		(*it).arrange();
	}
}

void LayoutRect::setSize(float x, float y) {
	if (size.x == x && size.y == y) {
		return;
	}

	size.x = x;
	size.y = y;
	rearrangeAttachments();
}

void LayoutRect::setPosition(float x, float y) {
	if (position.x == x && position.y == y) {
		return;
	}

	position.x = x;
	position.y = y;
	rearrangeAttachments();
}

glm::vec3 LayoutRect::getPosition() {
	return position;
}

glm::vec3 LayoutRect::getSize() {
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

void LayoutRect::clearAttachments() {
	attachments.clear();
}
