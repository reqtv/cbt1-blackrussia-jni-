// by reqtv & larevisegod
#ifndef __RAK_CLIENT_H
#define __RAK_CLIENT_H

#include "RakPeer.h"
#include "RakClientInterface.h" 






class RakClient : public RakPeer, public RakClientInterface
{

public:
	
	RakClient();
	
	
	virtual ~RakClient();

	
	
	
	
	
	
	
	
	
	bool Connect( const char* host, unsigned short serverPort, unsigned short clientPort, unsigned int depreciated, int threadSleepTimer );

	
	
	
	
	void Disconnect( unsigned int blockDuration, unsigned char orderingChannel=0 );
	
    
	
	
	
	
	
	void InitializeSecurity( const char *privKeyP, const char *privKeyQ );
	
	
	
	void SetPassword( const char *_password );
	
	
	
	bool HasPassword( void ) const;
	
	
	
	
	
	
	
	
	
	bool Send( const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel );
	
	
	
	
	
	
	
	
	bool Send( RakNet::BitStream * bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel );
	
	
	
	
	
	
	Packet* Receive( void );
	
	
	
	void DeallocatePacket( Packet *packet );
	
	
	
	void PingServer( void );
	
	
	
	
	
	
	
	
	
	
	
	
	void PingServer( const char* host, unsigned short serverPort, unsigned short clientPort, bool onlyReplyOnAcceptingConnections );
	
	
	int GetAveragePing( void );
	
	
	
	int GetLastPing( void ) const;
	
	
	
	int GetLowestPing( void ) const;
	
	
	
	
	
	
	
	
	
	
	
	int GetPlayerPing( const PlayerID playerId );
	
	
	
	
	void StartOccasionalPing( void );
	
	
	
	
	void StopOccasionalPing( void );
	
	
	
	bool IsConnected( void ) const;
	
	
	
	
	
	
	
	
	unsigned int GetSynchronizedRandomInteger( void ) const;
	
	
	
	
	
	
	
	
	
	
	
	bool GenerateCompressionLayer( unsigned int inputFrequencyTable[ 256 ], bool inputLayer );
	
	
	
	
	
	bool DeleteCompressionLayer( bool inputLayer );
	
	
	
	
	
	void RegisterAsRemoteProcedureCall( int* uniqueID, void ( *functionPointer ) ( RPCParameters *rpcParms ) );

	
	
	
	
	
	void RegisterClassMemberRPC( int* uniqueID, void *functionPointer );
	
	
	
	
	void UnregisterAsRemoteProcedureCall( int* uniqueID );
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, const char *data, unsigned int bitLength, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );

	
	
	
	
	void SetTrackFrequencyTable( bool b );
	
	
	
	
	
	
	
	bool GetSendFrequencyTable( unsigned int outputFrequencyTable[ 256 ] );
	
	
	
	float GetCompressionRatio( void ) const;

	
	
	float GetDecompressionRatio( void ) const;

	
	
	
	void AttachPlugin( PluginInterface *messageHandler );

	
	
	void DetachPlugin( PluginInterface *messageHandler );
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	RakNet::BitStream * GetStaticServerData( void );
	
	
	
	
	
	
	
	
	
	
	
	
	
	void SetStaticServerData( const char *data, const int length );
	
	
	
	
	
	
	
	
	
	
	
	
	RakNet::BitStream * GetStaticClientData( const PlayerID playerId );
	
	
	
	
	
	
	
	void SetStaticClientData( const PlayerID playerId, const char *data, const int length );
	
	
	
	
	
	
	
	
	void SendStaticClientDataToServer( void );
	
	
	
	PlayerID GetServerID( void ) const;
	
	
	
	
	PlayerID GetPlayerID( void ) const;

	
	PlayerID GetInternalID( void ) const;
	
	
	
	
	const char* PlayerIDToDottedIP( const PlayerID playerId ) const;
	
	
	
	
	void PushBackPacket( Packet *packet, bool pushAtHead );

	
	void SetRouterInterface( RouterInterface *routerInterface );

	
	void RemoveRouterInterface( RouterInterface *routerInterface );

	
	
	
	void SetTimeoutTime( RakNetTime timeMS );
	
	
	
	
	
	
	
	
	bool SetMTUSize( int size );

	
	
	int GetMTUSize( void ) const;	
	
	
	
	
	void AllowConnectionResponseIPMigration( bool allow );
	
	
	
	
	
	
	
	
	void AdvertiseSystem( const char *host, unsigned short remotePort, const char *data, int dataLength );
	
	
	
	
	RakNetStatisticsStruct * const GetStatistics( void );

	
	
	
	
	
	
	void ApplyNetworkSimulator( double maxSendBPS, unsigned short minExtraPing, unsigned short extraPingVariance);

	
	
	bool IsNetworkSimulatorActive( void );
	
	
	
	PlayerIndex GetPlayerIndex( void );
	
private:

	
	int GetOtherClientIndexByPlayerID( const PlayerID playerId );
	int GetFreeOtherClientIndex( void );
	RakNet::BitStream password;
	
	struct OtherClientsStruct
	{
		
		
		PlayerID playerId;
		
		
		short ping;
		
		
		RakNet::BitStream staticData;
		
		
		bool isActive;
	}
	
	otherClients[ 32 ];
	unsigned int seed;
	unsigned int nextSeed;
	RakNetTime nextSeedUpdate;
	PlayerIndex localPlayerIndex;
	PlayerID externalPlayerID;
};

#endif
