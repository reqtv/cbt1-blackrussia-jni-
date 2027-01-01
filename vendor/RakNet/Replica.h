// by reqtv & larevisegod
#ifndef __REPLICA_H
#define __REPLICA_H

#include "NetworkIDGenerator.h"
#include "PacketPriority.h"
#include "ReplicaEnums.h"







class Replica : public NetworkIDGenerator
{
public:
	
	
	
	
	
	
	
	
	
	
	
	virtual ReplicaReturnResult SendConstruction( RakNetTime currentTime, PlayerID playerId, RakNet::BitStream *outBitStream, bool *includeTimestamp )=0;

	
	
	
	
	
	virtual void SendDestruction(RakNet::BitStream *outBitStream, PlayerID playerId)=0;

	
	
	
	
	virtual ReplicaReturnResult ReceiveDestruction(RakNet::BitStream *inBitStream, PlayerID playerId)=0;

	
	
	
	
	
	
	
	
	
	virtual ReplicaReturnResult SendScopeChange(bool inScope, RakNet::BitStream *outBitStream, RakNetTime currentTime, PlayerID playerId)=0;

	
	
	
	
	virtual ReplicaReturnResult ReceiveScopeChange(RakNet::BitStream *inBitStream,PlayerID playerId)=0;

	
	
	
	
	
	
	
	
	
	
	
	virtual ReplicaReturnResult Serialize(bool *sendTimestamp, RakNet::BitStream *outBitStream, RakNetTime lastSendTime, PacketPriority *priority, PacketReliability *reliability, RakNetTime currentTime, PlayerID playerId)=0;

	
	
	
	
	
	virtual ReplicaReturnResult Deserialize(RakNet::BitStream *inBitStream, RakNetTime timestamp, RakNetTime lastDeserializeTime, PlayerID playerId )=0;
};

#endif
