#include "../include/inflate.h"

#include "../return_codes.h"

#ifdef ZLIB
#include <zlib.h>

int InflateStream(Buffer *source, Buffer *dest)
{
	z_stream stream;

	int status_code = Z_OK;

	stream.zalloc = Z_NULL;
	stream.zfree = Z_NULL;
	stream.opaque = Z_NULL;
	stream.next_in = Z_NULL;
	stream.avail_in = 0;

	status_code = inflateInit(&stream);

	if (status_code != Z_OK)
	{
		goto CleanUp;
	}

	stream.avail_in = source->size;
	stream.next_in = source->data;

	stream.avail_out = dest->capacity;
	stream.next_out = dest->data;

	status_code = inflate(&stream, Z_NO_FLUSH);

CleanUp:
	inflateEnd(&stream);

	if (stream.total_out != dest->capacity)
	{
		return ERROR_DATA_INVALID;
	}

	switch (status_code)
	{
	case Z_STREAM_END:
		dest->size = dest->capacity;
		return SUCCESS;

	case Z_MEM_ERROR:
		return ERROR_OUT_OF_MEMORY;

	default:
		return ERROR_DATA_INVALID;
	}
}

#endif

#ifdef LIBDEFLATE
#include <libdeflate.h>

int InflateStream(Buffer *source, Buffer *dest)
{
	struct libdeflate_decompressor *decompressor = libdeflate_alloc_decompressor();

	if (decompressor == NULL)
	{
		return ERROR_OUT_OF_MEMORY;
	}

	int status_code = libdeflate_zlib_decompress(decompressor, source->data, source->size, dest->data, dest->capacity, NULL);

	libdeflate_free_decompressor(decompressor);

	if (status_code == LIBDEFLATE_SUCCESS)
	{
		dest->size = dest->capacity;
		return SUCCESS;
	}

	return ERROR_DATA_INVALID;
}

#endif

#ifdef ISAL
#include <include/igzip_lib.h>

int InflateStream(Buffer *source, Buffer *dest)
{
	struct inflate_state state;
	isal_inflate_init(&state);

	state.avail_in = source->size;
	state.next_in = source->data;
	state.avail_out = dest->capacity;
	state.next_out = dest->data;
	state.crc_flag = ISAL_ZLIB;

	int status_code = isal_inflate(&state);

	if (state.total_out != dest->capacity)
	{
		return ERROR_DATA_INVALID;
	}

	if (status_code == ISAL_DECOMP_OK)
	{
		dest->size = dest->capacity;
		return SUCCESS;
	}

	return ERROR_DATA_INVALID;
}

#endif

#if !defined(ZLIB) && !defined(LIBDEFLATE) && !defined(ISAL)
#error "Unsupported library"
#endif
