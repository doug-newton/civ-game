
	glTexSubImage2D(GL_TEXTURE_2D, 0,
			0, // xoffset (from left)
			0, // yoffset (from bottom)
			char_width,
			height,
			GL_RED,
			GL_UNSIGNED_BYTE,
			data_a);

