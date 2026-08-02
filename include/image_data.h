#ifndef LAB_2_INCLUDE_IMAGE_DATA_H_
#define LAB_2_INCLUDE_IMAGE_DATA_H_

#include <stdbool.h>

typedef struct
{
	int width;
	int height;

	char bit_depth;
	char color_type;
	char compression_method;
	char filter_method;
	char interlace_method;

	bool only_grayscale;	// Indicates that only grayscale colors are used in image

	int palette_size;
	unsigned char palette[768];
} ImageData;

#endif	  // LAB_2_INCLUDE_IMAGE_DATA_H_
