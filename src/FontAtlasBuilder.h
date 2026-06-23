#ifndef FONT_ATLAS_BUILDER
#define FONT_ATLAS_BUILDER

#include "Texture.h"

class FontAtlasBuilder {

	public:

		static Texture createFontTexture();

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
