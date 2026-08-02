#include "../include/buffer.h"

#include "../return_codes.h"

#include <stdlib.h>

int CreateBuffer(Buffer *buffer, int size)
{
	buffer->data = malloc(size);

	if (buffer->data == NULL)
	{
		return ERROR_OUT_OF_MEMORY;
	}

	buffer->capacity = size;

	return SUCCESS;
}

int ExpandBuffer(Buffer *buffer, int size)
{
	unsigned char *ptr = realloc(buffer->data, size);

	if (ptr == NULL)
	{
		return ERROR_OUT_OF_MEMORY;
	}

	buffer->data = ptr;
	buffer->capacity = size;

	return SUCCESS;
}

void ClearBuffer(Buffer *buffer)
{
	free(buffer->data);
}
