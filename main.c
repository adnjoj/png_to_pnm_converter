#include "include/decoder.h"
#include "include/inflate.h"
#include "include/parser.h"
#include "include/parsing_utils.h"
#include "return_codes.h"

#include <stdio.h>

void PrintErrorMessage(int status_code);

int main(int argc, char **argv)
{
	if (argc < 3)
	{
		PrintErrorMessage(ERROR_DATA_INVALID);
		return ERROR_DATA_INVALID;
	}

	int status_code = SUCCESS;

	FILE *in = fopen(argv[1], "rb");
	FILE *out = NULL;

	if (in == NULL)
	{
		PrintErrorMessage(ERROR_CANNOT_OPEN_FILE);
		return ERROR_CANNOT_OPEN_FILE;
	}

	ImageData image_data = {};
	image_data.only_grayscale = 1;

	Buffer encoded_data = {};
	Buffer inf_data = {};
	Buffer raw_data = {};

	status_code = ParsePNGImage(in, &image_data, &encoded_data);

	if (status_code != SUCCESS)
		goto CleanUp;

	fclose(in);
	in = NULL;

	int scanline_size = ScanlineSize(image_data);
	int inf_data_size = image_data.height * scanline_size;
	int raw_data_size = image_data.width * image_data.height * 3;

	if (CreateBuffer(&inf_data, inf_data_size) != SUCCESS || CreateBuffer(&raw_data, raw_data_size) != SUCCESS)
	{
		status_code = ERROR_OUT_OF_MEMORY;
		goto CleanUp;
	}

	status_code = InflateStream(&encoded_data, &inf_data);

	if (status_code != SUCCESS)
		goto CleanUp;

	status_code = RevertFilters(&image_data, &inf_data);

	if (status_code != SUCCESS)
		goto CleanUp;

	status_code = GetRawData(&image_data, &inf_data, &raw_data);

	if (status_code != SUCCESS)
		goto CleanUp;

	out = fopen(argv[2], "wb");

	if (out == NULL)
	{
		status_code = ERROR_CANNOT_OPEN_FILE;
		goto CleanUp;
	}

	status_code = WriteConvertedImage(out, &image_data, &raw_data);

CleanUp:
	PrintErrorMessage(status_code);

	if (in != NULL)
		fclose(in);

	if (out != NULL)
		fclose(out);

	ClearBuffer(&encoded_data);
	ClearBuffer(&inf_data);
	ClearBuffer(&raw_data);

	return status_code;
}

void PrintErrorMessage(int status_code)

{
	switch (status_code)
	{
	case SUCCESS:
		break;

	case ERROR_DATA_INVALID:
		fprintf(stderr, "Error: input file is not a valid png\n");
		break;

	case ERROR_OUT_OF_MEMORY:
		fprintf(stderr, "Error: cannot allocate enough space\n");
		break;

	case ERROR_CANNOT_OPEN_FILE:
		fprintf(stderr, "Error: failed to open file\n");
		break;

	case ERROR_UNSUPPORTED:
		fprintf(stderr, "Error: provided png contains features that are not supported by this converter\n");
		break;

	case ERROR_PARAMETER_INVALID:
		fprintf(stderr, "Error: wrong arguments count\n");
		break;

	default:
		fprintf(stderr, "Unknown error ¯\\_(ツ)_/¯?\n");
		break;
	}
}
