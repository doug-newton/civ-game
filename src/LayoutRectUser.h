#ifndef LAYOUT_RECT_USER_H
#define LAYOUT_RECT_USER_H

#include "LayoutRect.h"

class LayoutRectUser {
	public:
		LayoutRectUser();
		LayoutRectUser(LayoutRectUser&& other);

		//	react to position and size requests from the layout system
		virtual void onLayoutSetPosition(float x, float y) = 0;
		virtual void onLayoutSetSize(float w, float h) = 0;

	protected:
		void align(
			LayoutRectUser *child,
			Align parentAlign,
			Align childAlign
		);

		void constrain(
			LayoutRectUser *child,
			ConstraintDim dim,
			ConstraintMethod method,
			ConstraintFactorType factorType,
			float factor
		);
		void constrainSelf(
			LayoutRectUser *parent,
			ConstraintDim dim,
			ConstraintMethod method,
			ConstraintFactorType factorType,
			float factor
		);

		//	update the layout system
		void setLayoutRectPosition(float x, float y);
		void setLayoutRectSize(float w, float h);

	private:
		LayoutRect layoutRect;
};

#endif
