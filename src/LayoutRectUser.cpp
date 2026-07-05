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

void LayoutRectUser::align(
	LayoutRectUser *child,
	Align parentAlign,
	Align childAlign
) {
	layoutRect.align(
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

void LayoutRectUser::constrain(
	LayoutRectUser *child,
	ConstraintDim dim,
	ConstraintMethod method,
	ConstraintFactorType factorType,
	float factor
) {
	layoutRect.constrain(
		&child->layoutRect,
		dim,
		method,
		factorType,
		factor
	);
}

void LayoutRectUser::constrainSelf(
	LayoutRectUser *parent,
	ConstraintDim dim,
	ConstraintMethod method,
	ConstraintFactorType factorType,
	float factor
) {
	parent->constrain(
		this,
		dim,
		method,
		factorType,
		factor
	);
}
