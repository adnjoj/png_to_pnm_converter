#ifndef LAB_2_INCLUDE_PARSING_UTILS_H_
#define LAB_2_INCLUDE_PARSING_UTILS_H_

#include <stdio.h>

#define BPP(im_data) im_data.color_type == 2 ? 3 : 1

#define ScanlineSize(im_data) (im_data.width * (BPP(im_data)) + 1)

#define IsLetter(value) (('a' <= value && value <= 'z') || ('A' <= value && value <= 'Z'))

int BEBytesToInt(const unsigned char *bytes);

/*
 * Parses an integer number in range 0..(2^31 - 1)
 * -1 is returned if failed to parse
 */
int ParseBEInt(FILE *in);

#endif	  // LAB_2_INCLUDE_PARSING_UTILS_H_
