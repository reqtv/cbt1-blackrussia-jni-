// by reqtv & larevisegod
#ifndef __RAK_SERVER_INTERFACE_H
#define __RAK_SERVER_INTERFACE_H

#include "NetworkTypes.h"
#include "PacketPriority.h"
#include "RakPeerInterface.h"
#include "BitStream.h"
#include "RakNetStatistics.h" 
#include "Export.h"




class RAK_DLL_EXPORT RakServerInterface
{

public:
		
	virtual ~RakServerInterface() {}

	
	
	
	
	
	
	
	virtual bool Start( unsigned short AllowedPlayers, unsigned int depreciated, int threadSleepTimer, unsigned short port, const char *forceHostAddress=0 )=0;
	
	
	
	
	virtual void InitializeSecurity( const char *privateKeyE, const char *privateKeyN )=0;

	
	
	virtual void DisableSecurity( void )=0;
	
	
	
	
	virtual void SetPassword( const char *_password )=0;
	
	
	
	virtual bool HasPassword( void )=0;
	
	
	
	
	virtual void Disconnect( unsigned int blockDuration, unsigned char orderingChannel=0 )=0;
	
	
	
	
	
	
	
	
	
	
	
	virtual bool Send( const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast )=0;
	
	
	
	
	
	
	
	
	
	
	virtual bool Send( RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast )=0;
	
	
	
	
	
	
	virtual Packet* Receive( void )=0;
	
	
	
	virtual void Kick( const PlayerID playerId )=0;
	
	
	
	virtual void DeallocatePacket( Packet *packet )=0;
	
	
	
	
	
	virtual void SetAllowedPlayers( unsigned short AllowedPlayers )=0;
	
	
	
	
	virtual unsigned short GetAllowedPlayers( void ) const=0;
	
	
	
	
	virtual unsigned short GetConnectedPlayers( void )=0;
	
	
	
	
	
	
	
	
	
	
	virtual void GetPlayerIPFromID( const PlayerID playerId, char returnValue[ 22 ], unsigned short *port )=0;
	
	
	
	virtual void PingPlayer( const PlayerID playerId )=0;
	
	
	
	
	virtual int GetAveragePing( const PlayerID playerId )=0;
	
	
	
	
	virtual int GetLastPing( const PlayerID playerId )=0;
	
	
	
	
	virtual int GetLowestPing( const PlayerID playerId )=0;
	
	
	
	virtual void StartOccasionalPing( void )=0;
	
	
	virtual void StopOccasionalPing( void )=0;
	
	
	virtual bool IsActive( void ) const=0;
	
	
	
	
	
	
	
	
	virtual unsigned int GetSynchronizedRandomInteger( void ) const=0;
	
	
	virtual void StartSynchronizedRandomInteger( void )=0;
	
	
	virtual void StopSynchronizedRandomInteger( void )=0;

	
	
	
	
	
	
	
	
	
	
	virtual bool GenerateCompressionLayer( unsigned int inputFrequencyTable[ 256 ], bool inputLayer )=0;
	
	
	
	
	
	virtual bool DeleteCompressionLayer( bool inputLayer )=0;
	
	
	
	
	
	virtual void RegisterAsRemoteProcedureCall( int* uniqueID, void ( *functionPointer ) ( RPCParameters *rpcParms ) )=0;

	
	
	
	
	
	virtual void RegisterClassMemberRPC( int* uniqueID, void *functionPointer )=0;

	
	
	
	virtual void UnregisterAsRemoteProcedureCall( int* uniqueID )=0;

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	virtual bool RPC( int* uniqueID, const char *data, unsigned int bitLength, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget )=0;

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	virtual bool RPC( int* uniqueID, RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget )=0;

	
	
	
	
	virtual void SetTrackFrequencyTable( bool b )=0;
	
	
	
	
	
	
	
	virtual bool GetSendFrequencyTable( unsigned int outputFrequencyTable[ 256 ] )=0;
	
	
	
	virtual float GetCompressionRatio( void ) const=0;
	
	
	
	virtual float GetDecompressionRatio( void ) const=0;
	
	
	
	
	virtual void AttachPlugin( PluginInterface *messageHandler )=0;

	
	
	virtual void DetachPlugin( PluginInterface *messageHandler )=0;
	
	
	
	
	
	
	virtual RakNet::BitStream * GetStaticServerData( void )=0;
	
	
	
	
	
	virtual void SetStaticServerData( const char *data, const int length )=0;
	
	
	
	
	
	
	
	virtual void SetRelayStaticClientData( bool b )=0;
	
	
	
	
	
	
	
	virtual void SendStaticServerDataToClient( const PlayerID playerId )=0;

	
	
	
	
	
	virtual void SetOfflinePingResponse( const char *data, const unsigned int length )=0;
	
	
	
	
	
	
	
	virtual RakNet::BitStream * GetStaticClientData( const PlayerID playerId )=0;
	
	
	
	
	
	virtual void SetStaticClientData( const PlayerID playerId, const char *data, const int length )=0;
	
	
	
	
	
	
	virtual void ChangeStaticClientData( const PlayerID playerChangedId, PlayerID playerToSendToId )=0;
	
	
	
	
	virtual unsigned int GetNumberOfAddresses( void )=0;
	
	
	
	
	
	virtual const char* GetLocalIP( unsigned int index )=0;

	
	
	virtual PlayerID GetInternalID( void ) const=0;

	
	
	
	virtual void PushBackPacket( Packet *packet, bool pushAtHead )=0;

	
	virtual void SetRouterInterface( RouterInterface *routerInterface )=0;

	
	virtual void RemoveRouterInterface( RouterInterface *routerInterface )=0;
	
	
	
	
	virtual int GetIndexFromPlayerID( const PlayerID playerId )=0;
	
	
	
	
	virtual PlayerID GetPlayerIDFromIndex( int index )=0;

	
	
	virtual void AddToBanList( const char *IP )=0;

	
	
	virtual void RemoveFromBanList( const char *IP )=0;

	
	virtual void ClearBanList( void )=0;

	
	
	
	virtual bool IsBanned( const char *IP )=0;
	
	
	
	
	virtual bool IsActivePlayerID( const PlayerID playerId )=0;

	
	
	
	
	virtual void SetTimeoutTime( RakNetTime timeMS, const PlayerID target )=0;
	
	
	
	
	
	
	
	
	virtual bool SetMTUSize( int size )=0;
	
	
	
	virtual int GetMTUSize( void ) const=0;

	
	
	
	
	
	
	virtual void AdvertiseSystem( const char *host, unsigned short remotePort, const char *data, int dataLength )=0;
	
	
	
	
	
	
	virtual RakNetStatisticsStruct * const GetStatistics( const PlayerID playerId )=0;

	
	
	
	
	
	
	virtual void ApplyNetworkSimulator( double maxSendBPS, unsigned short minExtraPing, unsigned short extraPingVariance)=0;

	
	
	virtual bool IsNetworkSimulatorActive( void )=0;
};

#endif
