#ifndef LAYOUT_RECT_USER_H
#define LAYOUT_RECT_USER_H

#include "LayoutRect.h"

class LayoutRectUser {
	public:
		LayoutRectUser();
		LayoutRectUser(LayoutRectUser&& other);

		virtual void onLayoutSetPosition(float x, float y) = 0;
		virtual void onLayoutSetSize(float w, float h) = 0;

	protected:
		void attach(
			AlignmentType parentXAlignment,
			AlignmentType parentYAlignment,
			LayoutRectUser *child,
			AlignmentType childXAlignment,
			AlignmentType childYAlignment
		);

		void setLayoutRectPosition(float x, float y);
		void setLayoutRectSize(float w, float h);

	private:
		LayoutRect layoutRect;
};

#endif
