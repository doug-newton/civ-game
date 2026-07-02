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
	LayoutRectUser *child,
	Align parentAlign,
	Align childAlign
) {
	layoutRect.attach(
		parentAlign,
		&child->layoutRect,
		childAlign
	);
}

void LayoutRectUser::setLayoutRectPosition(float x, float y) {
	layoutRect.setPosition(x, y);
}

void LayoutRectUser::setLayoutRectSize(float w, float h) {
	layoutRect.setSize(w, h);
}
