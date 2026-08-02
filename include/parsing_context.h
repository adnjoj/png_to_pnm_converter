#ifndef LAB_2_INCLUDE_PARSING_CONTEXT_H_
#define LAB_2_INCLUDE_PARSING_CONTEXT_H_

#include <stdbool.h>

typedef struct
{
	bool IHDRParsed;
	bool PLTEParsed;
	bool IDATParsed;
	bool IENDParsed;

	int prev_chunk;
	int curr_chunk;
	int curr_chunk_length;
	bool is_critical_chunk;
} ParsingContext;

#endif	  // LAB_2_INCLUDE_PARSING_CONTEXT_H_
