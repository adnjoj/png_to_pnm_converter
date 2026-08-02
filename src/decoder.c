#include "../include/decoder.h"

#include "../include/parsing_utils.h"
#include "../return_codes.h"

#include <math.h>
#include <stdlib.h>

#define PaethPredictor(a, b, c)                                                                                        \
	abs(b - c) <= abs(a - c) && abs(b - c) <= abs(a + b - c - c) ? a : (abs(a - c) <= abs(a + b - c - c) ? b : c)

int RevertFilters(ImageData *im_data, Buffer *buffer)
{
	int bpp = BPP((*im_data));
	int scanline_size = ScanlineSize((*im_data));

	int filtration_type = 0;

	for (int x = 0; x < buffer->size; x++)
	{
		if (x % scanline_size == 0)
		{
			filtration_type = buffer->data[x];
			continue;
		}

		switch (filtration_type)
		{
		case 0:
			break;

		case 1:	   // Sub
			if (x % scanline_size - 1 - bpp >= 0)
				buffer->data[x] += buffer->data[x - bpp];
			break;

		case 2:	   // Up
			if (x - scanline_size >= 0)
				buffer->data[x] += buffer->data[x - scanline_size];
			break;

		case 3:	   // Average
			if (x % scanline_size - 1 - bpp < 0 && x - scanline_size < 0)
				break;
			else if (x % scanline_size - 1 - bpp < 0)
				buffer->data[x] += floor((double)buffer->data[x - scanline_size] / 2);
			else if (x - scanline_size < 0)
				buffer->data[x] += floor((double)buffer->data[x - bpp] / 2);
			else
				buffer->data[x] += floor(((double)buffer->data[x - scanline_size] + (double)buffer->data[x - bpp]) / 2);
			break;

		case 4:	   // Paeth
			if (x % scanline_size - 1 - bpp < 0 && x - scanline_size < 0)
				break;
			if (x % scanline_size - 1 - bpp < 0)
				buffer->data[x] += buffer->data[x - scanline_size];
			else if (x - scanline_size < 0)
				buffer->data[x] += buffer->data[x - bpp];
			else
				buffer->data[x] +=
					PaethPredictor(buffer->data[x - bpp], buffer->data[x - scanline_size], buffer->data[x - scanline_size - bpp]);
			break;

		default:
			return ERROR_DATA_INVALID;
		}
	}

	return SUCCESS;
}

int GetRawData(ImageData *im_data, Buffer *in, Buffer *out)
{
	int scanline_size = ScanlineSize((*im_data));

	for (int x = 0, i = 0; i <= in->size;)
	{
		if (i % scanline_size == 0)
		{
			i++;
			continue;
		}

		int processing_result = SUCCESS;

		switch (im_data->color_type)
		{
		case 0:
			if (i > in->size)
			{
				processing_result = ERROR_DATA_INVALID;
			}
			else
			{
				out->data[x++] = in->data[i++];
			}

			break;

		case 2:
			if (i + 2 > in->size)
			{
				processing_result = ERROR_DATA_INVALID;
			}
			else
			{
				out->data[x++] = in->data[i++];
				out->data[x++] = in->data[i++];
				out->data[x++] = in->data[i++];
			}

			break;

		case 3:
			if (i > in->size)
			{
				processing_result = ERROR_DATA_INVALID;
			}
			else
			{
				int color = in->data[i++];

				if (color >= im_data->palette_size)
				{
					processing_result = ERROR_DATA_INVALID;
					break;
				}

				if (!(im_data->palette[color * 3] == im_data->palette[color * 3 + 1] &&
					  im_data->palette[color * 3] == im_data->palette[color * 3 + 2]))
				{
					im_data->only_grayscale = 0;
				}

				out->data[x++] = im_data->palette[color * 3];
				out->data[x++] = im_data->palette[color * 3 + 1];
				out->data[x++] = im_data->palette[color * 3 + 2];
			}

			break;

		default:
			return ERROR_DATA_INVALID;
		}

		if (processing_result != SUCCESS)
		{
			return ERROR_DATA_INVALID;
		}
	}

	out->size = 3 * im_data->width * im_data->height;

	return SUCCESS;
}
