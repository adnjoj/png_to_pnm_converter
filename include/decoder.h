#ifndef LAB_2_INCLUDE_DECODER_H_
#define LAB_2_INCLUDE_DECODER_H_

#include "buffer.h"
#include "image_data.h"

#include <stdio.h>

int RevertFilters(ImageData *im_data, Buffer *buffer);

int GetRawData(ImageData *im_data, Buffer *in, Buffer *out);

#endif	  // LAB_2_INCLUDE_DECODER_H_
