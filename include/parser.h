#ifndef LAB_2_INCLUDE_PARSER_H_
#define LAB_2_INCLUDE_PARSER_H_

#include "buffer.h"
#include "image_data.h"

#include <stdio.h>

int ParsePNGImage(FILE *in, ImageData *im_data, Buffer *out);

int WriteConvertedImage(FILE *out, ImageData *id, Buffer *b);

#endif	  // LAB_2_INCLUDE_PARSER_H_
