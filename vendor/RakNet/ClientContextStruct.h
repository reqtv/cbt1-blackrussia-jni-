// by reqtv & larevisegod
#ifndef __CLIENT_CONTEXT_STRUCT_H
#define __CLIENT_CONTEXT_STRUCT_H

#ifdef _COMPATIBILITY_1
#elif defined(_WIN32)

#endif
#include "NetworkTypes.h"
#include "MTUSize.h"

class RakPeer;

#ifdef __USE_IO_COMPLETION_PORTS

struct ClientContextStruct
{
	HANDLE handle; 
};

struct ExtendedOverlappedStruct
{
	OVERLAPPED overlapped;
	char data[ MAXIMUM_MTU_SIZE ]; 
	int length; 
	unsigned int binaryAddress;
	unsigned short port;
	RakPeer *rakPeer;
	bool read; 
};

#endif

#endif
