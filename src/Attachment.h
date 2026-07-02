#ifndef ATTACHMENT_H
#define ATTACHMENT_H

class LayoutRect;

enum class Align {
	TOP,
	RIGHT,
	BOTTOM,
	LEFT,
	CENTER_X,
	CENTER_Y,
	TOP_LEFT,
	TOP_CENTER,
	TOP_RIGHT,
	LEFT_CENTER,
	CENTER,
	RIGHT_CENTER,
	BOTTOM_LEFT,
	BOTTOM_CENTER,
	BOTTOM_RIGHT
};

/*
                   TOP_LEFT            TOP_RIGHT
                      |    TOP_CENTER      |
                      |         |          |
                      |         |          |
                      |         |          |
                      X         X          X
                       ####################.........................TOP
                       #                  #
                       #                  #
                       #      CENTER      #  ,--RIGHT_CENTER
                       #        |         # /
         LEFT_CENTER--X#        X.........#X...................CENTER_Y
                       #        .         #
                       #        .         #
                       #        .         #
                       #        .         #
                       ####################......................BOTTOM
                      X.        X         .X
                     / .        |         . \
                    /  .   BOTTOM_CENTER  .  \
                   /   .        .         .   \
                  /    .        .         .    \
       BOTTOM_LEFT     .        .         .     BOTTOM_RIGHT
                       .        .         .
                       .        .         .
                       LEFT     CENTER_X  RIGHT
 */


class Attachment {

	public:
		Attachment(
			LayoutRect *parentRect,
			Align parentAlign,
			LayoutRect *childRect,
			Align childAlign
		);

		void arrange();

	private:
		LayoutRect *parentRect;
		Align parentAlign;
		LayoutRect *childRect;
		Align childAlign;
};

#endif
