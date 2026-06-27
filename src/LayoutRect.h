#ifndef LAYOUT_RECT_H
#define LAYOUT_RECT_H

#include <glm/glm.hpp>
#include <vector>
#include "Attachment.h"

class LayoutRect {

	public:
		void recalculateChildren();

		void setPosition(float x, float y);
		void setSize(float x, float y);
		glm::vec2 getPosition();
		glm::vec2 getSize();

		void addChildAttachment(
			AlignmentType parentXAlignment,
			AlignmentType parentYAlignment,
			LayoutRect *childRect,
			AlignmentType childXAlignment,
			AlignmentType childYAlignment
		);

	protected:
		glm::vec2 position;
		glm::vec2 size;

	private:
		std::vector<Attachment> attachments;
};

#endif
