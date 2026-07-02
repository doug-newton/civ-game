#include "Attachment.h"
#include "LayoutRect.h"

Attachment::Attachment(
	LayoutRect *parentRect,
	Align parentAlign,
	LayoutRect *childRect,
	Align childAlign
)
	:
		parentRect(parentRect),
		parentAlign(parentAlign),
		childRect(childRect),
		childAlign(childAlign)
{
}

void Attachment::arrange() {
	//	default = child's current position (no effect)
	glm::vec2 dest = childRect->getPosition();

	glm::vec2 parentPos = parentRect->getPosition();
	glm::vec2 parentSize = parentRect->getSize();
	glm::vec2 childSize = childRect->getSize();

	/*
	 * Set the dest (child's center) to the anchor point.
	 */

	switch (parentAlign) {

		case Align::LEFT:
		case Align::TOP_LEFT:
		case Align::LEFT_CENTER:
		case Align::BOTTOM_LEFT:
			dest.x = parentPos.x - parentSize.x/2;
			break;

		case Align::CENTER:
		case Align::CENTER_X:
		case Align::TOP_CENTER:
		case Align::BOTTOM_CENTER:
			dest.x = parentPos.x;
			break;

		case Align::RIGHT:
		case Align::TOP_RIGHT:
		case Align::RIGHT_CENTER:
		case Align::BOTTOM_RIGHT:
			dest.x = parentPos.x + parentSize.x/2;
			break;

		default:
			break;
	}

	switch (parentAlign) {
		case Align::TOP:
		case Align::TOP_LEFT:
		case Align::TOP_CENTER:
		case Align::TOP_RIGHT:
			dest.y = parentPos.y - parentSize.y/2;
			break;

		case Align::LEFT_CENTER:
		case Align::CENTER:
		case Align::RIGHT_CENTER:
		case Align::CENTER_Y:
			dest.y = parentPos.y;
			break;

		case Align::BOTTOM:
		case Align::BOTTOM_LEFT:
		case Align::BOTTOM_CENTER:
		case Align::BOTTOM_RIGHT:
			dest.y = parentPos.y + parentSize.y/2;
			break;

		default:
			break;
	}

	/*
	 * Push or pull the child by half its height or width
	 * (reverse translation) so that its top/left/bottom/right
	 * aligns with the anchor position.
	 */

	switch (childAlign) {

		case Align::LEFT:
		case Align::TOP_LEFT:
		case Align::LEFT_CENTER:
		case Align::BOTTOM_LEFT:
			dest.x += childSize.x / 2;
			break;

		case Align::RIGHT:
		case Align::TOP_RIGHT:
		case Align::RIGHT_CENTER:
		case Align::BOTTOM_RIGHT:
			dest.x -= childSize.x/2;
			break;

		default:
			break;
	}

	switch (childAlign) {
		case Align::TOP:
		case Align::TOP_LEFT:
		case Align::TOP_CENTER:
		case Align::TOP_RIGHT:
			dest.y += childSize.y/2;
			break;

		case Align::BOTTOM:
		case Align::BOTTOM_LEFT:
		case Align::BOTTOM_CENTER:
		case Align::BOTTOM_RIGHT:
			dest.y -= childSize.y/2;
			break;

		default:
			break;
	}

	childRect->setPosition(dest.x, dest.y);
}
