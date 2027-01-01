// by reqtv & larevisegod
#ifndef __INTERNAL_PACKET_H
#define __INTERNAL_PACKET_H

#include "PacketPriority.h"
#include "NetworkTypes.h"




typedef unsigned short OrderingIndexType;

typedef unsigned short SplitPacketIdType;
typedef unsigned int SplitPacketIndexType;









typedef unsigned short MessageNumberType;


struct InternalPacket
{
	
	
	
	
	MessageNumberType messageNumber;
	
	unsigned packetNumber;
	

	
	PacketPriority priority;
	
	PacketReliability reliability;
	
	unsigned char orderingChannel;
	
	OrderingIndexType orderingIndex;
	
	SplitPacketIdType splitPacketId;
	
	SplitPacketIndexType splitPacketIndex;
	
	SplitPacketIndexType splitPacketCount;
	
	RakNetTimeNS creationTime;
	
	RakNetTimeNS nextActionTime;
	
	unsigned int dataBitLength;
	
	unsigned char *data;
	
	unsigned histogramMarker;
};

#endif

