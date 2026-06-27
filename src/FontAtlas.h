#ifndef FONT_ATLAS_H
#define FONT_ATLAS_H

#include "glad_and_glfw.h"
#include "Texture.h"

class FontAtlas {

	public:

		static const float WIDTH_TO_HEIGHT_RATIO;
		static const float HEIGHT_TO_WIDTH_RATIO;

		static Texture createFontTexture();

		static void getGlyphPosition(char c, int *row, int *col);
		static void getGlyphPosition(char c, float *row, float *col);

	private:

		static void loadGlyphSet(unsigned char glyphs[][13], int numGlyphs, char startingChar);
		static void createPixels(unsigned char source[13], unsigned char *dest);

		static int glyphsPerRow;
		static int glyphsPerColumn;

		static int glyphPixelWidth;
		static int glyphPixelHeight;

		static int numberGlyphCount;
		static int uppercaseGlyphCount;
		static int lowercaseGlyphCount;

		static unsigned char numberGlyphs[][13];
		static unsigned char uppercaseGlyphs[][13];
		static unsigned char lowercaseGlyphs[][13];

};

#endif
