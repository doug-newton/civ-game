#ifndef LAYOUT_RECT_H
#define LAYOUT_RECT_H

#include <glm/glm.hpp>
#include <vector>
#include "Attachment.h"

class LayoutRectUser;

class LayoutRect {

	public:
		LayoutRect();
		LayoutRect(LayoutRectUser *user);

		LayoutRect(LayoutRect&& other) noexcept;
		LayoutRect& operator=(LayoutRect&& other);

		LayoutRect(const LayoutRect& other) = delete;
		LayoutRect& operator=(const LayoutRect& other) = delete;

		void rearrangeAttachments();

		void setPosition(float x, float y);
		void setSize(float x, float y);
		glm::vec3 getPosition();
		glm::vec3 getSize();

		void attach(
			AlignmentType parentXAlignment,
			AlignmentType parentYAlignment,
			LayoutRect *childRect,
			AlignmentType childXAlignment,
			AlignmentType childYAlignment
		);

		void clearAttachments();

		void setUser(LayoutRectUser *user);

	protected:
		glm::vec3 position;
		glm::vec3 size;

	private:
		LayoutRectUser *user;
		std::vector<Attachment> attachments;

		void notifyUserSetPosition(float x, float y);
		void notifyUserSetSize(float x, float y);
};

#endif
