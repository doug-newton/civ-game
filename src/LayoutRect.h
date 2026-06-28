#ifndef LAYOUT_RECT_H
#define LAYOUT_RECT_H

#include <glm/glm.hpp>
#include <vector>
#include "Attachment.h"

class LayoutRect {

	public:
		LayoutRect();

		LayoutRect(LayoutRect&& other) noexcept;
		LayoutRect& operator=(LayoutRect&& other);

		LayoutRect(const LayoutRect& other) = delete;
		LayoutRect& operator=(const LayoutRect& other) = delete;

		void rearrangeAttachments();

		virtual void setPosition(float x, float y);
		virtual void setSize(float x, float y);
		glm::vec3 getPosition();
		glm::vec3 getSize();

		void addChildAttachment(
			AlignmentType parentXAlignment,
			AlignmentType parentYAlignment,
			LayoutRect *childRect,
			AlignmentType childXAlignment,
			AlignmentType childYAlignment
		);

		void clearAttachments();

	private:
		glm::vec3 position;
		glm::vec3 size;

		std::vector<Attachment> attachments;
};

#endif
