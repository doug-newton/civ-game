#include "LayoutRect.h"
#include "LayoutRectUser.h"

LayoutRect::LayoutRect()
	:
		position(0.0f, 0.0f, 0.0f),
		size(1.0f, 1.0f, 1.0f),
		user(nullptr)
{}

LayoutRect::LayoutRect(LayoutRectUser *user)
	:
		position(0.0f, 0.0f, 0.0f),
		size(1.0f, 1.0f, 1.0f),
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
	notifyUserSetSize(x, y);
}

void LayoutRect::setPosition(float x, float y) {
	if (position.x == x && position.y == y) {
		return;
	}

	position.x = x;
	position.y = y;

	rearrangeAttachments();
	notifyUserSetPosition(x, y);
}

glm::vec3 LayoutRect::getPosition() {
	return position;
}

glm::vec3 LayoutRect::getSize() {
	return size;
}

void LayoutRect::attach(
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

void LayoutRect::setUser(LayoutRectUser *user) {
	this->user = user;
}

void LayoutRect::notifyUserSetPosition(float x, float y) {
	if (user != nullptr) {
		user->onLayoutSetPosition(x, y);
	}
}

void LayoutRect::notifyUserSetSize(float x, float y) {
	if (user != nullptr) {
		user->onLayoutSetSize(x, y);
	}
}
