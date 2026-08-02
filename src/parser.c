#include "../include/image_data.h"
#include "../include/inflate.h"
#include "../include/parsing_context.h"
#include "../include/parsing_utils.h"
#include "../return_codes.h"

#include <stdio.h>

enum supported_chunks
{
	IHDR = 1229472850,
	PLTE = 1347179589,
	IDAT = 1229209940,
	IEND = 1229278788
};

int ParseSignature(FILE *in)
{
	unsigned char signature[8];
	unsigned char expected[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };

	if (fread(signature, 1, 8, in) != 8)
	{
		return ERROR_DATA_INVALID;
	}

	for (int i = 0; i < 8; i++)
	{
		if (signature[i] != expected[i])
		{
			return ERROR_DATA_INVALID;
		}
	}

	return SUCCESS;
}

int ParseIHDR(FILE *in, ImageData *im_data, ParsingContext *context)
{
	if (context->curr_chunk_length != 13)
	{
		return ERROR_DATA_INVALID;
	}

	im_data->width = ParseBEInt(in);
	im_data->height = ParseBEInt(in);

	if (im_data->width < 0 || im_data->height < 0 || fread(&im_data->bit_depth, 1, 1, in) != 1 ||
		fread(&im_data->color_type, 1, 1, in) != 1 || fread(&im_data->compression_method, 1, 1, in) != 1 ||
		fread(&im_data->filter_method, 1, 1, in) != 1 || fread(&im_data->interlace_method, 1, 1, in) != 1)
	{
		return ERROR_DATA_INVALID;
	}

	char ct = im_data->color_type;

	if (ct != 0 && ct != 2 && ct != 3 && ct != 4 && ct != 6)
	{
		return ERROR_DATA_INVALID;
	}

	if ((ct != 0 && ct != 2 && ct != 3) || im_data->bit_depth != 8 || im_data->compression_method != 0 ||
		im_data->filter_method != 0 || im_data->interlace_method != 0)
	{
		return ERROR_UNSUPPORTED;
	}

	return SUCCESS;
}

int ParsePLTE(FILE *in, ImageData *im_data, ParsingContext *context)
{
	if (context->IDATParsed || context->PLTEParsed || im_data->color_type == 0 || context->curr_chunk_length % 3 != 0 ||
		context->curr_chunk_length / 3 > (1 << im_data->bit_depth))
	{
		return ERROR_DATA_INVALID;
	}

	im_data->palette_size = context->curr_chunk_length / 3;

	for (int i = 0; i < context->curr_chunk_length; i += 3)
	{
		char colors[3];

		if (fread(colors, 1, 3, in) != 3)
		{
			return ERROR_DATA_INVALID;
		}

		im_data->palette[i] = colors[0];
		im_data->palette[i + 1] = colors[1];
		im_data->palette[i + 2] = colors[2];
	}

	return SUCCESS;
}

int ParseIDAT(FILE *in, Buffer *out, ImageData *im_data, ParsingContext *context)
{
	if (context->IDATParsed && context->prev_chunk != IDAT)
	{
		return ERROR_DATA_INVALID;
	}

	if (im_data->color_type == 3 && !context->PLTEParsed)
	{
		return ERROR_DATA_INVALID;
	}

	if (out->size + context->curr_chunk_length > out->capacity)
	{
		if (ExpandBuffer(out, out->size * 2 + context->curr_chunk_length) != SUCCESS)
		{
			return ERROR_OUT_OF_MEMORY;
		}
	}

	if (fread(out->data + out->size, 1, context->curr_chunk_length, in) != context->curr_chunk_length)
	{
		return ERROR_DATA_INVALID;
	}

	out->size += context->curr_chunk_length;

	return SUCCESS;
}

int ParseIEND(FILE *in, ParsingContext *context)
{
	char crc[5];

	if (fread(crc, 1, 5, in) != 4)
	{
		return ERROR_DATA_INVALID;
	}

	if (context->curr_chunk_length != 0 || !feof(in))
	{
		return ERROR_DATA_INVALID;
	}

	return SUCCESS;
}

int ParseChunk(FILE *in, ImageData *im_data, Buffer *out, ParsingContext *context)
{
	context->curr_chunk_length = ParseBEInt(in);
	context->curr_chunk = ParseBEInt(in);
	context->is_critical_chunk = ('A' << 24) <= context->curr_chunk && context->curr_chunk <= ('Z' << 24);

	if (context->curr_chunk_length < 0 || context->curr_chunk < 0)
	{
		return ERROR_DATA_INVALID;
	}

	if (!context->IHDRParsed && context->curr_chunk != IHDR)
	{
		return ERROR_DATA_INVALID;
	}

	if (!IsLetter((context->curr_chunk & 255)) || !IsLetter(((context->curr_chunk >> 8) & 255)) ||
		!IsLetter(((context->curr_chunk >> 16) & 255)) || !IsLetter(((context->curr_chunk >> 24) & 255)))
	{
		return ERROR_DATA_INVALID;
	}

	int parsing_result = SUCCESS;

	switch (context->curr_chunk)
	{
	case IHDR:
		parsing_result = ParseIHDR(in, im_data, context);
		context->IHDRParsed = 1;
		break;

	case PLTE:
		parsing_result = ParsePLTE(in, im_data, context);
		context->PLTEParsed = 1;
		break;

	case IDAT:
		parsing_result = ParseIDAT(in, out, im_data, context);
		context->IDATParsed = 1;
		break;

	case IEND:
		parsing_result = ParseIEND(in, context);
		context->IENDParsed = 1;
		return parsing_result;

	default:
		if (context->is_critical_chunk)
			return ERROR_UNSUPPORTED;

		if (fseek(in, context->curr_chunk_length, SEEK_CUR) < 0)
			return ERROR_DATA_INVALID;
	}

	if (parsing_result != SUCCESS)
	{
		return parsing_result;
	}

	if (fseek(in, 4, SEEK_CUR) < 0)
	{
		return ERROR_DATA_INVALID;
	}

	context->prev_chunk = context->curr_chunk;

	return SUCCESS;
}

int ParsePNGImage(FILE *in, ImageData *im_data, Buffer *out)
{
	int status_code = SUCCESS;

	ParsingContext context = {};

	if (ParseSignature(in) != SUCCESS)
	{
		return ERROR_DATA_INVALID;
	}

	if (CreateBuffer(out, 256 * 1024) != SUCCESS)
	{
		return ERROR_OUT_OF_MEMORY;
	}

	while (!context.IENDParsed)
	{
		status_code = ParseChunk(in, im_data, out, &context);

		if (status_code != SUCCESS)
		{
			break;
		}
	}

	return status_code;
}

int WriteConvertedImage(FILE *out, ImageData *im_data, Buffer *raw_b)
{
	char l = snprintf(NULL, 0, "%d %d\n255\n", im_data->width, im_data->height);

	char *file_type = "P6\n";
	char dimensions_str[64];

	if (im_data->color_type == 0 || (im_data->color_type == 3 && im_data->only_grayscale))
	{
		file_type = "P5\n";
	}

	snprintf(dimensions_str, l + 1, "%d %d\n255\n", im_data->width, im_data->height);

	if (fwrite(file_type, 1, 3, out) != 3 || fwrite(dimensions_str, 1, l, out) != l)
	{
		return ERROR_CANNOT_OPEN_FILE;
	}

	if (im_data->color_type == 3 && im_data->only_grayscale)
	{
		for (int i = 0, x = 0; i < raw_b->size; i += 3, x += 1)
			raw_b->data[x] = raw_b->data[i];

		raw_b->size /= 3;
	}

	if (fwrite(raw_b->data, 1, raw_b->size, out) != raw_b->size)
	{
		return ERROR_CANNOT_OPEN_FILE;
	}

	return SUCCESS;
}
