#ifndef ATTACHMENT_H
#define ATTACHMENT_H

#include "RelativePoint.h"

class Attachment {

	public:
		Attachment(
			LayoutRect *parentRect,
			AlignmentType parentXAlignment,
			AlignmentType parentYAlignment,
			LayoutRect *childRect,
			AlignmentType childXAlignment,
			AlignmentType childYAlignment
		);

		void arrange();

	private:
		LayoutRect *parentRect;
		LayoutRect *childRect;
		RelativePoint parentPoint;
		RelativePoint childPoint;

};

#endif
