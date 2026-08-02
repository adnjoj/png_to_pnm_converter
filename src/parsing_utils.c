#include <stdio.h>

int BEBytesToInt(const unsigned char *bytes)
{
	return (bytes[0] << 24) + (bytes[1] << 16) + (bytes[2] << 8) + bytes[3];
}

int ParseBEInt(FILE *in)
{
	unsigned char bytes[4];

	if (fread(bytes, 1, 4, in) != 4)
	{
		return -1;
	}

	return BEBytesToInt(bytes);
}
