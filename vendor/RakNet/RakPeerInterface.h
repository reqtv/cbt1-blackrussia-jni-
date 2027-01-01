// by reqtv & larevisegod
#ifndef __RAK_PEER_INTERFACE_H
#define __RAK_PEER_INTERFACE_H

#include "PacketPriority.h"
#include "NetworkTypes.h"
#include "Export.h"


namespace RakNet
{
	class BitStream;
}
class PluginInterface;
struct RPCMap;
struct RakNetStatisticsStruct;
class RouterInterface;




class RAK_DLL_EXPORT RakPeerInterface
{
public:
	
	virtual ~RakPeerInterface()	{}

	
	
	
	
	
	
	
	
	
	
	virtual bool Initialize( unsigned short maxConnections, unsigned short localPort, int _threadSleepTimer, const char *forceHostAddress=0 )=0;

	
	
	
	
	
	
	
	
	
	virtual void InitializeSecurity(const char *pubKeyE, const char *pubKeyN, const char *privKeyP, const char *privKeyQ )=0;

	
	
	virtual void DisableSecurity( void )=0;

	
	
	
	
	virtual void SetMaximumIncomingConnections( unsigned short numberAllowed )=0;

	
	
	virtual unsigned short GetMaximumIncomingConnections( void ) const=0;

	
	
	
	
	virtual void SetIncomingPassword( const char* passwordData, int passwordDataLength )=0;

	
	
	
	virtual void GetIncomingPassword( char* passwordData, int *passwordDataLength  )=0;

	
	
	
	
	
	
	
	
	
	
	
	virtual bool Connect( const char* host, unsigned short remotePort, char* passwordData, int passwordDataLength )=0;

	
	
	
	
	virtual void Disconnect( unsigned int blockDuration, unsigned char orderingChannel=0 )=0;

	
	
	virtual bool IsActive( void ) const=0;

	
	
	
	virtual bool GetConnectionList( PlayerID *remoteSystems, unsigned short *numberOfSystems ) const=0;

	
	
	
	
	
	
	
	
	
	
	virtual bool Send( const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast )=0;

	
	
	
	
	
	
	
	
	virtual bool Send( RakNet::BitStream * bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast )=0;

	
	
	
	
	
	virtual Packet* Receive( void )=0;

	
	
	virtual void DeallocatePacket( Packet *packet )=0;

	
	
	virtual unsigned short GetMaximumNumberOfPeers( void ) const=0;

	
	
	
	
	
	virtual void RegisterAsRemoteProcedureCall( int* uniqueID, void ( *functionPointer ) ( RPCParameters *rpcParms ) )=0;

	
	
	
	
	
	virtual void RegisterClassMemberRPC( int* uniqueID, void *functionPointer )=0;

	
	
	
	virtual void UnregisterAsRemoteProcedureCall( int* uniqueID )=0;

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	virtual bool RPC( int* uniqueID, const char *data, unsigned int bitLength, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget )=0;

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	virtual bool RPC( int* uniqueID, RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget )=0;

	
	
	
	
	
	virtual void CloseConnection( const PlayerID target, bool sendDisconnectionNotification, unsigned char orderingChannel=0 )=0;

	
	
	
	virtual int GetIndexFromPlayerID( const PlayerID playerId )=0;

	
	
	
	
	virtual PlayerID GetPlayerIDFromIndex( int index )=0;

	
	
	
	virtual void AddToBanList( const char *IP, RakNetTime milliseconds=0 )=0;

	
	
	virtual void RemoveFromBanList( const char *IP )=0;

	
	virtual void ClearBanList( void )=0;

	
	
	
	virtual bool IsBanned( const char *IP )=0;

	
	
	
	
	virtual void Ping( const PlayerID target )=0;

	
	
	
	
	virtual void Ping( const char* host, unsigned short remotePort, bool onlyReplyOnAcceptingConnections )=0;

	
	
	
	virtual int GetAveragePing( const PlayerID playerId )=0;

	
	
	
	virtual int GetLastPing( const PlayerID playerId ) const=0;

	
	
	
	virtual int GetLowestPing( const PlayerID playerId ) const=0;

	
	
	virtual void SetOccasionalPing( bool doPing )=0;

	
	
	
	
	
	virtual RakNet::BitStream * GetRemoteStaticData( const PlayerID playerId )=0;

	
	
	
	
	
	virtual void SetRemoteStaticData( const PlayerID playerId, const char *data, const int length )=0;

	
	
	
	
	virtual void SendStaticData( const PlayerID target )=0;

	
	
	
	
	
	virtual void SetOfflinePingResponse( const char *data, const unsigned int length )=0;

	
	
	
	virtual PlayerID GetInternalID( void ) const=0;

	
	
	
	virtual PlayerID GetExternalID( const PlayerID target ) const=0;

	
	
	
	
	virtual void SetTimeoutTime( RakNetTime timeMS, const PlayerID target )=0;

	
	
	
	
	
	
	
	
	virtual bool SetMTUSize( int size )=0;

	
	
	virtual int GetMTUSize( void ) const=0;

	
	virtual unsigned GetNumberOfAddresses( void )=0;

	
	virtual const char* GetLocalIP( unsigned int index )=0;

	
	
	
	virtual const char* PlayerIDToDottedIP( const PlayerID playerId ) const=0;

	
	
	
	
	
	virtual void IPToPlayerID( const char* host, unsigned short remotePort, PlayerID *playerId )=0;

	
	
	
	virtual void AllowConnectionResponseIPMigration( bool allow )=0;

	
	
	
	
	
	
	
	virtual void AdvertiseSystem( const char *host, unsigned short remotePort, const char *data, int dataLength )=0;

	
	
	
	
	
	virtual void SetSplitMessageProgressInterval(int interval)=0;

	
	
	
	
	virtual void SetUnreliableTimeout(RakNetTime timeoutMS)=0;

	
	
	
	
	
	virtual void SetCompileFrequencyTable( bool doCompile )=0;

	
	
	
	
	
	
	virtual bool GetOutgoingFrequencyTable( unsigned int outputFrequencyTable[ 256 ] )=0;

	
	
	
	
	
	
	
	
	
	
	virtual bool GenerateCompressionLayer( unsigned int inputFrequencyTable[ 256 ], bool inputLayer )=0;

	
	
	
	
	virtual bool DeleteCompressionLayer( bool inputLayer )=0;

	
	
	virtual float GetCompressionRatio( void ) const=0;

	
	
	virtual float GetDecompressionRatio( void ) const=0;

	
	
	
	
	virtual void AttachPlugin( PluginInterface *plugin )=0;

	
	
	virtual void DetachPlugin( PluginInterface *messageHandler )=0;

	
	
	
	
	virtual void PushBackPacket( Packet *packet, bool pushAtHead )=0;

	
	
	virtual void SetRouterInterface( RouterInterface *routerInterface )=0;

	
	
	virtual void RemoveRouterInterface( RouterInterface *routerInterface )=0;

	
	
	
	
	
	
	
	virtual void ApplyNetworkSimulator( double maxSendBPS, unsigned short minExtraPing, unsigned short extraPingVariance)=0;

	
	
	virtual bool IsNetworkSimulatorActive( void )=0;

	

	
	
	
	
	
	virtual RakNetStatisticsStruct * const GetStatistics( const PlayerID playerId )=0;

	
	
	virtual RPCMap *GetRPCMap( const PlayerID playerId)=0;


};

#endif
