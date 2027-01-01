// by reqtv & larevisegod
#ifndef __NETWORK_TYPES_H
#define __NETWORK_TYPES_H

#include "RakNetDefines.h"
#include "Export.h"


namespace RakNet
{
	class BitStream;
};


#define BITS_TO_BYTES(x) (((x)+7)>>3)
#define BYTES_TO_BITS(x) ((x)<<3)


typedef unsigned char UniqueIDType;
typedef unsigned short PlayerIndex;
typedef unsigned char RPCIndex;
const int MAX_RPC_MAP_SIZE=((RPCIndex)-1)-1;
const int UNDEFINED_RPC_INDEX=((RPCIndex)-1);


typedef unsigned char MessageID;



#ifdef __GET_TIME_64BIT
typedef long long RakNetTime;
typedef long long RakNetTimeNS;
#else
typedef unsigned int RakNetTime;
typedef long long RakNetTimeNS;
#endif



struct RAK_DLL_EXPORT PlayerID
{
	
	unsigned int binaryAddress;
	
	unsigned short port;

	
	
	char *ToString(bool writePort=true) const;

	
	void SetBinaryAddress(const char *str);

	PlayerID& operator = ( const PlayerID& input )
	{
		binaryAddress = input.binaryAddress;
		port = input.port;
		return *this;
	}

	bool operator==( const PlayerID& right ) const;
	bool operator!=( const PlayerID& right ) const;
	bool operator > ( const PlayerID& right ) const;
	bool operator < ( const PlayerID& right ) const;
};

struct RAK_DLL_EXPORT NetworkID
{
	
	
	
	
	static bool peerToPeerMode;

	
	
	PlayerID playerId;
	unsigned short localSystemId;

	NetworkID& operator = ( const NetworkID& input );

	static bool IsPeerToPeerMode(void);
	static void SetPeerToPeerMode(bool isPeerToPeer);
	bool operator==( const NetworkID& right ) const;
	bool operator!=( const NetworkID& right ) const;
	bool operator > ( const NetworkID& right ) const;
	bool operator < ( const NetworkID& right ) const;
};


#define PlayerID_Size 6


struct Packet
{
	
	PlayerIndex playerIndex;

	
	PlayerID playerId;

	
	
	unsigned int length;

	
	unsigned int bitSize;

	
	unsigned char* data;

	
	
	bool deleteData;
};

class RakPeerInterface;


struct RPCParameters
{
	
	unsigned char *input;

	
	unsigned int numberOfBitsOfData;

	
	PlayerID sender;

	
	RakPeerInterface *recipient;

	
	
	

	
	
	
	
	RakNet::BitStream *replyToSender;
};


const PlayerIndex UNASSIGNED_PLAYER_INDEX = 65535;


const PlayerID UNASSIGNED_PLAYER_ID =
{
	0xFFFFFFFF, 0xFFFF
};


const NetworkID UNASSIGNED_NETWORK_ID =
{
	{0xFFFFFFFF, 0xFFFF}, 65535
};

const int PING_TIMES_ARRAY_SIZE = 5;







































#define REGISTER_STATIC_RPC(networkObject, functionName) (networkObject)->RegisterAsRemoteProcedureCall((#functionName),(functionName))















#define CLASS_MEMBER_ID(className, functionName) #className "_" #functionName
#define REGISTER_CLASS_MEMBER_RPC(networkObject, className, functionName) {union {void (__cdecl className::*cFunc)( RPCParameters *rpcParms ); void* voidFunc;}; cFunc=&className::functionName; networkObject->RegisterClassMemberRPC(CLASS_MEMBER_ID(className, functionName),voidFunc);}














#define UNREGISTER_STATIC_RPC(networkObject,functionName) (networkObject)->UnregisterAsRemoteProcedureCall((#functionName))







#define UNREGISTER_CLASS_MEMBER_RPC(networkObject, className, functionName) (networkObject)->UnregisterAsRemoteProcedureCall((#className "_" #functionName))

#endif

