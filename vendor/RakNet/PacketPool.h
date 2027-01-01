// by reqtv & larevisegod
/*
#ifndef __PACKET_POOL
#define __PACKET_POOL
#include "SimpleMutex.h"
#include "DS_Queue.h"

struct Packet;

class PacketPool
{

public:
	PacketPool();
	~PacketPool();

	static void AddReference(void);
	static void RemoveReference(void);
	Packet* GetPointer( void );
	void ReleasePointer( Packet *p );
	void ClearPool( void );
	static inline PacketPool* Instance()
	{
		return I;
	}

private:
	DataStructures::Queue<Packet*> pool;
	SimpleMutex poolMutex;
	static PacketPool *I;
	static int referenceCount;
#ifdef _DEBUG
	int packetsReleased;
#endif
};

#endif

*/