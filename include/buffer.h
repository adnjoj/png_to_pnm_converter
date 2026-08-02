#ifndef LAB_2_INCLUDE_BUFFER_H_
#define LAB_2_INCLUDE_BUFFER_H_

typedef struct
{
	int capacity;
	int size;
	unsigned char *data;
} Buffer;

int CreateBuffer(Buffer *buffer, int size);

int ExpandBuffer(Buffer *buffer, int size);

void ClearBuffer(Buffer *buffer);

#endif	  // LAB_2_INCLUDE_BUFFER_H_
