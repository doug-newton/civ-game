#ifndef LAYOUT_RECT_H
#define LAYOUT_RECT_H

#include <glm/glm.hpp>
#include <vector>
#include "Alignment.h"
#include "Constraint.h"

class LayoutRectUser;

class LayoutRect {

	public:
		LayoutRect();
		LayoutRect(LayoutRectUser *user);

		LayoutRect(LayoutRect&& other) noexcept;
		LayoutRect& operator=(LayoutRect&& other);

		LayoutRect(const LayoutRect& other) = delete;
		LayoutRect& operator=(const LayoutRect& other) = delete;

		void setUser(LayoutRectUser *user);

		void setPosition(float x, float y);
		glm::vec2 getPosition();

		void setSize(float x, float y);
		glm::vec2 getSize();

		void align(
			Align parentAlign,
			LayoutRect *childRect,
			Align childAlign
		);
		void applyAlignments();
		void deleteAlignments();

		void constrain(
			LayoutRect *child,
			ConstraintDim dim,
			ConstraintMethod method,
			ConstraintFactorType factorType,
			float factor
		);
		void applyConstraints();
		void deleteConstraints();

	protected:
		glm::vec2 position;
		glm::vec2 size;

	private:
		LayoutRectUser *user;
		std::vector<Alignment> alignments;
		std::vector<Constraint> constraints;

		void addParentAlignment(Alignment* alignment);
		void addParentConstraint(Constraint* constraint);
		void applyParentAlignments();
		void applyParentConstraints();
		std::vector<Alignment*> parentAlignments;
		std::vector<Constraint*> parentConstraints;
};

#endif
