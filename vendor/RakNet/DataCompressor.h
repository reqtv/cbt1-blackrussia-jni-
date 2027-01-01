// by reqtv & larevisegod
#ifndef __DATA_COMPRESSOR_H
#define __DATA_COMPRESSOR_H

#include "DS_HuffmanEncodingTree.h"
#include "Export.h"


class RAK_DLL_EXPORT DataCompressor
{
public:
	static void Compress( unsigned char *userData, unsigned sizeInBytes, RakNet::BitStream * output );
	static unsigned DecompressAndAllocate( RakNet::BitStream * input, unsigned char **output );
};

#endif
