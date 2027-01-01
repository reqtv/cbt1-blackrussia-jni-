// by reqtv & larevisegod
#include "InternalPacketPool.h"
#include <assert.h>

InternalPacketPool::InternalPacketPool()
{	
	
	pool.ClearAndForceAllocation( 64 );
	unsigned i;
	for (i=0; i < 64; i++)
		pool.Push(new InternalPacket);
}

InternalPacketPool::~InternalPacketPool()
{
	ClearPool();
}

void InternalPacketPool::ClearPool( void )
{
	while ( pool.Size() )
		delete pool.Pop();
}
/*
InternalPacket* InternalPacketPool::GetPointer( void )
{
	if ( pool.Size() )
		return pool.Pop();
	return new InternalPacket;

}
*/

void InternalPacketPool::ReleasePointer( InternalPacket *p )
{
	if ( p == 0 )
	{
		
#ifdef _DEBUG
		assert( 0 );
#endif
		return ;
	}
	
#ifdef _DEBUG
	p->data=0;
#endif
	
	pool.Push( p );
	
}

