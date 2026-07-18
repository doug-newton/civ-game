#ifndef FONT_ATLAS_H
#define FONT_ATLAS_H

#include "glad_and_glfw.h"
#include "Texture.h"

class FontAtlas {

	public:

		static constexpr float WIDTH_TO_HEIGHT_RATIO = 1.625f; //	13 divided by 8
		static constexpr float HEIGHT_TO_WIDTH_RATIO = 0.615385f; //	8 divided by 13

		static Texture createFontTexture();

		static void getGlyphPosition(char c, int *row, int *col);
		static void getGlyphPosition(char c, float *row, float *col);

	private:

		static constexpr int glyphPixelWidth = 8;
		static constexpr int glyphPixelHeight = 13;

		static void loadGlyphSet(unsigned char glyphs[][13], int numGlyphs, char startingChar);
		static void createPixels(unsigned char source[13], unsigned char *dest);

		static constexpr int glyphsPerRow = 8;
		static constexpr int glyphsPerColumn = 16;

		static constexpr int numberGlyphCount = 10;
		static constexpr int uppercaseGlyphCount = 26;
		static constexpr int lowercaseGlyphCount = 26;

		static unsigned char numberGlyphs[][13];
		static unsigned char uppercaseGlyphs[][13];
		static unsigned char lowercaseGlyphs[][13];

};

#endif
