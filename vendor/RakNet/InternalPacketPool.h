// by reqtv & larevisegod
#ifndef __INTERNAL_PACKET_POOL
#define __INTERNAL_PACKET_POOL
#include "DS_Queue.h"
#include "InternalPacket.h"



class InternalPacketPool
{
public:
	
	
	InternalPacketPool();
	
	
	~InternalPacketPool();
	
	
	
	InternalPacket* GetPointer( void )
	{if ( pool.Size() )
		return pool.Pop();
	return new InternalPacket;}
	
	
	
	void ReleasePointer( InternalPacket *p );
	
	
	void ClearPool( void );

private:
	
	DataStructures::Queue<InternalPacket*> pool;
};

#endif

