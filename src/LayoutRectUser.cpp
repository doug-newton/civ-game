#include "LayoutRectUser.h"

LayoutRectUser::LayoutRectUser()
	:
		layoutRect(this)
{
}

LayoutRectUser::LayoutRectUser(LayoutRectUser&& other)
	:
		layoutRect(std::move(other.layoutRect))
{
	layoutRect.setUser(this);
}

void LayoutRectUser::attach(
	AlignmentType parentXAlignment,
	AlignmentType parentYAlignment,
	LayoutRectUser *child,
	AlignmentType childXAlignment,
	AlignmentType childYAlignment
) {
	layoutRect.attach(
		parentXAlignment,
		parentYAlignment,
		&child->layoutRect,
		childXAlignment,
		childYAlignment
	);
}

void LayoutRectUser::setLayoutRectPosition(float x, float y) {
	layoutRect.setPosition(x, y);
}

void LayoutRectUser::setLayoutRectSize(float w, float h) {
	layoutRect.setSize(w, h);
}
