// by reqtv & larevisegod
#ifndef __RAK_SERVER_H
#define __RAK_SERVER_H

#include "RakPeer.h"
#include "RakServerInterface.h"
#include "Export.h"






class RAK_DLL_EXPORT RakServer : public RakServerInterface, public RakPeer
{

public:
	
	RakServer();

	
	virtual ~RakServer();

	
	
	
	
	
	
	
	bool Start( unsigned short AllowedPlayers, unsigned int depreciated, int threadSleepTimer, unsigned short port, const char *forceHostAddress=0 );
	
	
	
	
	void InitializeSecurity( const char *privateKeyE, const char *privateKeyN );

	
	
	void DisableSecurity( void );
	
	
	
	
	void SetPassword( const char *_password );
	
	
	
	bool HasPassword( void );
	
	
	
	
	void Disconnect( unsigned int blockDuration, unsigned char orderingChannel=0 );
	
	
	
	
	
	
	
	
	
	
	
	bool Send( const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast );
	
	
	
	
	
	
	
	
	
	
	bool Send( RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast );
	
	
	
	
	
	
	Packet* Receive( void );
	
	
	
	void Kick( const PlayerID playerId );
	
	
	
	void DeallocatePacket( Packet *packet );
	
	
	
	
	
	void SetAllowedPlayers( unsigned short AllowedPlayers );
	
	
	
	
	unsigned short GetAllowedPlayers( void ) const;
	
	
	
	
	unsigned short GetConnectedPlayers( void );
	
	
	
	
	
	
	
	
	
	
	void GetPlayerIPFromID( const PlayerID playerId, char returnValue[ 22 ], unsigned short *port );
	
	
	
	void PingPlayer( const PlayerID playerId );
	
	
	
	
	int GetAveragePing( const PlayerID playerId );
	
	
	
	
	int GetLastPing( const PlayerID playerId );
	
	
	
	
	int GetLowestPing( const PlayerID playerId );
	
	
	
	void StartOccasionalPing( void );
	
	
	void StopOccasionalPing( void );
	
	
	bool IsActive( void ) const;
	
	
	
	
	
	
	
	
	unsigned int GetSynchronizedRandomInteger( void ) const;
	
	
	void StartSynchronizedRandomInteger( void );
	
	
	void StopSynchronizedRandomInteger( void );

	
	
	
	
	
	
	
	
	
	
	bool GenerateCompressionLayer( unsigned int inputFrequencyTable[ 256 ], bool inputLayer );
	
	
	
	
	
	bool DeleteCompressionLayer( bool inputLayer );

	
	
	
	
	void RegisterAsRemoteProcedureCall( int* uniqueID, void ( *functionPointer ) ( RPCParameters *rpcParms ) );

	
	
	
	
	
	void RegisterClassMemberRPC( int* uniqueID, void *functionPointer );

	
	
	
	void UnregisterAsRemoteProcedureCall( int* uniqueID );

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, const char *data, unsigned int bitLength, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );

	
	
	
	
	void SetTrackFrequencyTable( bool b );
	
	
	
	
	
	
	
	bool GetSendFrequencyTable( unsigned int outputFrequencyTable[ 256 ] );
	
	
	
	float GetCompressionRatio( void ) const;
	
	
	
	float GetDecompressionRatio( void ) const;
	
	
	
	
	void AttachPlugin( PluginInterface *messageHandler );

	
	
	void DetachPlugin( PluginInterface *messageHandler );
	
	
	
	
	
	
	RakNet::BitStream * GetStaticServerData( void );
	
	
	
	
	
	void SetStaticServerData( const char *data, const int length );
	
	
	
	
	
	
	
	void SetRelayStaticClientData( bool b );
	
	
	
	
	
	
	
	void SendStaticServerDataToClient( const PlayerID playerId );

	
	
	
	
	
	void SetOfflinePingResponse( const char *data, const unsigned int length );
	
	
	
	
	
	
	
	RakNet::BitStream * GetStaticClientData( const PlayerID playerId );
	
	
	
	
	
	void SetStaticClientData( const PlayerID playerId, const char *data, const int length );
	
	
	
	
	
	
	void ChangeStaticClientData( const PlayerID playerChangedId, PlayerID playerToSendToId );
	
	
	
	
	unsigned int GetNumberOfAddresses( void );
	
	
	
	
	
	const char* GetLocalIP( unsigned int index );

	
	
	PlayerID GetInternalID( void ) const;

	
	
	
	void PushBackPacket( Packet *packet, bool pushAtHead );

	
	void SetRouterInterface( RouterInterface *routerInterface );

	
	void RemoveRouterInterface( RouterInterface *routerInterface );
	
	
	
	
	int GetIndexFromPlayerID( const PlayerID playerId );
	
	
	
	
	PlayerID GetPlayerIDFromIndex( int index );

	
	
	void AddToBanList( const char *IP );

	
	
	void RemoveFromBanList( const char *IP );

	
	void ClearBanList( void );

	
	
	
	bool IsBanned( const char *IP );
	
	
	
	
	bool IsActivePlayerID( const PlayerID playerId );

	
	
	
	
	void SetTimeoutTime( RakNetTime timeMS, const PlayerID target );
	
	
	
	
	
	
	
	
	bool SetMTUSize( int size );
	
	
	
	int GetMTUSize( void ) const;

	
	
	
	
	
	
	void AdvertiseSystem( const char *host, unsigned short remotePort, const char *data, int dataLength );
	
	
	
	
	
	
	RakNetStatisticsStruct * const GetStatistics( const PlayerID playerId );

	
	
	
	
	
	
	void ApplyNetworkSimulator( double maxSendBPS, unsigned short minExtraPing, unsigned short extraPingVariance);

	
	
	virtual bool IsNetworkSimulatorActive( void );

private:
	unsigned int seed, nextSeed;
	RakNetTime broadcastPingsTime, nextSeedUpdate;
	bool synchronizedRandomInteger, relayStaticClientData;
};

#endif
