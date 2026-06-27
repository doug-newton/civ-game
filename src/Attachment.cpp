#include "Attachment.h"
#include "LayoutRect.h"

Attachment::Attachment(
	LayoutRect *parentRect,
	AlignmentType parentXAlignment,
	AlignmentType parentYAlignment,
	LayoutRect *childRect,
	AlignmentType childXAlignment,
	AlignmentType childYAlignment
)
	:
		parentRect(parentRect),
		childRect(childRect),
		parentPoint(parentRect, parentXAlignment, parentYAlignment),
		childPoint(childRect, childXAlignment, childYAlignment)
{
}

void Attachment::arrange() {
	glm::vec2 childPosition = parentPoint.getAbsolute() - childPoint.getRelative();
	childRect->setPosition(childPosition.x, childPosition.y);
}
