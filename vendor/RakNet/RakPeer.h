// by reqtv & larevisegod
#ifndef __RAK_PEER_H
#define __RAK_PEER_H

#include "Export.h"
#include "RakPeerInterface.h"
#include "ReliabilityLayer.h"
#include "RPCNode.h"
#include "RSACrypt.h"
#include "BitStream.h"
#include "SingleProducerConsumer.h"
#include "RPCMap.h"
#include "SimpleMutex.h"
#include "DS_OrderedList.h"

class HuffmanEncodingTree;
class PluginInterface;



struct PlayerIDAndIndex{PlayerID playerId;unsigned index;};
int RAK_DLL_EXPORT PlayerIDAndIndexComp( const PlayerID &key, const PlayerIDAndIndex &data ); 




class RAK_DLL_EXPORT RakPeer : public RakPeerInterface
{
public:
	
	RakPeer();

	
	virtual ~RakPeer();

	
	
	
	
	
	
	
	
	
	
	bool Initialize( unsigned short maxConnections, unsigned short localPort, int _threadSleepTimer, const char *forceHostAddress=0 );

	
	
	
	
	
	
	
	
	
	void InitializeSecurity(const char *pubKeyE, const char *pubKeyN, const char *privKeyP, const char *privKeyQ );

	
	
	void DisableSecurity( void );

	
	
	
	
	void SetMaximumIncomingConnections( unsigned short numberAllowed );

	
	
	unsigned short GetMaximumIncomingConnections( void ) const;

	
	
	
	
	void SetIncomingPassword( const char* passwordData, int passwordDataLength );

	
	
	
	void GetIncomingPassword( char* passwordData, int *passwordDataLength  );

	
	
	
	
	
	
	
	
	
	
	
	bool Connect( const char* host, unsigned short remotePort, char* passwordData, int passwordDataLength );

	
	
	
	
	void Disconnect( unsigned int blockDuration, unsigned char orderingChannel=0 );

	
	
	bool IsActive( void ) const;

	
	
	
	bool GetConnectionList( PlayerID *remoteSystems, unsigned short *numberOfSystems ) const;

	
	
	
	
	
	
	
	
	
	
	bool Send( const char *data, const int length, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast );

	
	
	
	
	
	
	
	
	bool Send( RakNet::BitStream * bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast );

	
	
	
	
	
	Packet* Receive( void );

	
	
	void DeallocatePacket( Packet *packet );

	
	unsigned short GetMaximumNumberOfPeers( void ) const;

	
	
	
	
	
	void RegisterAsRemoteProcedureCall( int* uniqueID, void ( *functionPointer ) ( RPCParameters *rpcParms ) );

	
	
	
	
	
	void RegisterClassMemberRPC( int* uniqueID, void *functionPointer );

	
	
	
	void UnregisterAsRemoteProcedureCall( int* uniqueID );

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, const char *data, unsigned int bitLength, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	bool RPC( int* uniqueID, RakNet::BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID, RakNet::BitStream *replyFromTarget );
	
	
	
	
	
	
	void CloseConnection( const PlayerID target, bool sendDisconnectionNotification, unsigned char orderingChannel=0 );

	
	
	
	int GetIndexFromPlayerID( const PlayerID playerId );

	
	
	
	
	PlayerID GetPlayerIDFromIndex( int index );

	
	
	
	void AddToBanList( const char *IP, RakNetTime milliseconds=0 );

	
	
	void RemoveFromBanList( const char *IP );

	
	void ClearBanList( void );

	
	
	
	bool IsBanned( const char *IP );
	
	
	
	
	
	void Ping( const PlayerID target );

	
	
	
	
	void Ping( const char* host, unsigned short remotePort, bool onlyReplyOnAcceptingConnections );

	
	
	
	int GetAveragePing( const PlayerID playerId );

	
	
	
	int GetLastPing( const PlayerID playerId ) const;

	
	
	
	int GetLowestPing( const PlayerID playerId ) const;

	
	
	void SetOccasionalPing( bool doPing );
	
	
	
	
	
	
	RakNet::BitStream * GetRemoteStaticData( const PlayerID playerId );

	
	
	
	
	
	void SetRemoteStaticData( const PlayerID playerId, const char *data, const int length );

	
	
	
	
	void SendStaticData( const PlayerID target );

	
	
	
	
	
	void SetOfflinePingResponse( const char *data, const unsigned int length );
	
	
	
	
	PlayerID GetInternalID( void ) const;

	
	
	
	PlayerID GetExternalID( const PlayerID target ) const;

	
	
    
	
	void SetTimeoutTime( RakNetTime timeMS, const PlayerID target );

	
	
	
	
	
	
	
	
	bool SetMTUSize( int size );

	
	
	int GetMTUSize( void ) const;

	
	unsigned GetNumberOfAddresses( void );

	
	const char* GetLocalIP( unsigned int index );

	
	
	
	const char* PlayerIDToDottedIP( const PlayerID playerId ) const;

	
	
	
	
	
	void IPToPlayerID( const char* host, unsigned short remotePort, PlayerID *playerId );

	
	
	
	void AllowConnectionResponseIPMigration( bool allow );

	
	
	
	
	
	
	
	void AdvertiseSystem( const char *host, unsigned short remotePort, const char *data, int dataLength );

	
	
	
	
	
	void SetSplitMessageProgressInterval(int interval);

	
	
	
	
	void SetUnreliableTimeout(RakNetTime timeoutMS);

	
	
	
	
	
	void SetCompileFrequencyTable( bool doCompile );

	
	
	
	
	
	
	bool GetOutgoingFrequencyTable( unsigned int outputFrequencyTable[ 256 ] );

	
	
	
	
	
	
	
	
	
	
	bool GenerateCompressionLayer( unsigned int inputFrequencyTable[ 256 ], bool inputLayer );

	
	
	
	
	bool DeleteCompressionLayer( bool inputLayer );

	
	
	float GetCompressionRatio( void ) const;

	
	
	float GetDecompressionRatio( void ) const;

	
	
	
	
	void AttachPlugin( PluginInterface *plugin );

	
	
	void DetachPlugin( PluginInterface *messageHandler );

	
	
	
	
	void PushBackPacket( Packet *packet, bool pushAtHead );

	
	
	void SetRouterInterface( RouterInterface *routerInterface );

	
	
	void RemoveRouterInterface( RouterInterface *routerInterface );

	
	
	
	
	
	
	
    void ApplyNetworkSimulator( double maxSendBPS, unsigned short minExtraPing, unsigned short extraPingVariance);

	
	
	bool IsNetworkSimulatorActive( void );

	

	
	
	
	
	
	RakNetStatisticsStruct * const GetStatistics( const PlayerID playerId );

	
	
	RPCMap *GetRPCMap( const PlayerID playerId);

	
	
	struct PingAndClockDifferential
	{
		unsigned short pingTime;
		RakNetTime clockDifferential;
	};

	
	
	struct RemoteSystemStruct
	{
		bool isActive; 
		PlayerID playerId;  
		PlayerID myExternalPlayerId;  
		ReliabilityLayer reliabilityLayer;  
		bool weInitiatedTheConnection; 
		PingAndClockDifferential pingAndClockDifferential[ PING_TIMES_ARRAY_SIZE ];  
		int pingAndClockDifferentialWriteIndex;  
		unsigned short lowestPing; 
		RakNetTime nextPingTime;  
		RakNetTime lastReliableSend; 
		RakNet::BitStream staticData; 
		RakNetTime connectionTime; 
		unsigned char AESKey[ 16 ]; 
		bool setAESKey; 
		RPCMap rpcMap; 
		enum ConnectMode {NO_ACTION, DISCONNECT_ASAP, DISCONNECT_ASAP_SILENTLY, DISCONNECT_ON_NO_ACK, REQUESTED_CONNECTION, HANDLING_CONNECTION_REQUEST, UNVERIFIED_SENDER, SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET, CONNECTED} connectMode;
	};

protected:

#ifdef _WIN32
	
	friend void __stdcall ProcessPortUnreachable( const unsigned int binaryAddress, const unsigned short port, RakPeer *rakPeer );
	friend void __stdcall ProcessNetworkPacket( const unsigned int binaryAddress, const unsigned short port, const char *data, const int length, RakPeer *rakPeer );
	friend unsigned __stdcall UpdateNetworkLoop( LPVOID arguments );
#else
	
	friend void ProcessPortUnreachable( const unsigned int binaryAddress, const unsigned short port, RakPeer *rakPeer );
	friend void ProcessNetworkPacket( const unsigned int binaryAddress, const unsigned short port, const char *data, const int length, RakPeer *rakPeer );
	friend void* UpdateNetworkLoop( void* arguments );
#endif

	
	Packet* ReceiveIgnoreRPC( void );

	int GetIndexFromPlayerID( const PlayerID playerId, bool calledFromNetworkThread );

	
	bool SendConnectionRequest( const char* host, unsigned short remotePort, char* passwordData, int passwordDataLength );
	
	
	
	RemoteSystemStruct *GetRemoteSystemFromPlayerID( const PlayerID playerID, bool calledFromNetworkThread, bool onlyActive) const;
	
	void ParseConnectionRequestPacket( RakPeer::RemoteSystemStruct *remoteSystem, PlayerID playerId, const char *data, int byteSize);
	
	void OnConnectionRequest( RakPeer::RemoteSystemStruct *remoteSystem, unsigned char *AESKey, bool setAESKey );
	
	void NotifyAndFlagForDisconnect( const PlayerID playerId, bool performImmediate, unsigned char orderingChannel );
	
	unsigned short GetNumberOfRemoteInitiatedConnections( void ) const;
	
	RemoteSystemStruct * AssignPlayerIDToRemoteSystemList( const PlayerID playerId, RemoteSystemStruct::ConnectMode connectionMode );
	
	void ShiftIncomingTimestamp( unsigned char *data, PlayerID playerId ) const;
	
	RakNetTime GetBestClockDifferential( const PlayerID playerId ) const;

	
	
	
	
	
	
	bool HandleRPCPacket( const char *data, int length, PlayerID playerId );

	
	
	
	
	void HandleRPCReplyPacket( const char *data, int length, PlayerID playerId );

#ifdef __USE_IO_COMPLETION_PORTS

	bool SetupIOCompletionPortSocket( int index );
#endif
	
	volatile bool endThreads;
	
	volatile bool isMainLoopThreadActive;
	bool occasionalPing;  
	
	unsigned short maximumNumberOfPeers;
	
	
	
	
	unsigned short maximumIncomingConnections;
	
	RakNet::BitStream localStaticData, offlinePingResponse;
	
	PlayerID myPlayerId;
	char incomingPassword[256];
	unsigned char incomingPasswordLength;

	
	
	
	
	RemoteSystemStruct* remoteSystemList;

	
	
	
	
	
	
	
	
	
	
	
	
	
	DataStructures::OrderedList<PlayerID, PlayerIDAndIndex, PlayerIDAndIndexComp> remoteSystemLookup;
	
	enum
	{
		
#ifdef _RAKNET_THREADSAFE
		transferToPacketQueue_Mutex,
		packetPool_Mutex,
		bufferedCommands_Mutex,
		requestedConnectionList_Mutex,
#endif
		offlinePingResponse_Mutex,
		NUMBER_OF_RAKPEER_MUTEXES
	};
	SimpleMutex rakPeerMutexes[ NUMBER_OF_RAKPEER_MUTEXES ];
	

	bool updateCycleIsRunning;
	

	
	

	unsigned int bytesSentPerSecond, bytesReceivedPerSecond;
	
	
	unsigned int validationInteger;
#ifdef _WIN32
	HANDLE
#else
	pthread_t
#endif
		processPacketsThreadHandle, recvfromThreadHandle;
	SimpleMutex incomingQueueMutex, banListMutex; 
	
	

	
	
	
	
	struct MemoryBlock
	{
		char *original, *copy;
		unsigned short size;
		NetworkID secondaryID;
		bool isAuthority;
		bool ( *synchronizationRules ) ( char*, char* );
	};

	struct BanStruct
	{
		char *IP;
		RakNetTime timeout; 
	};

	struct RequestedConnectionStruct
	{
		PlayerID playerId;
		RakNetTime nextRequestTime;
		unsigned char requestsMade;
		char *data;
		unsigned short dataLength;
		char outgoingPassword[256];
		unsigned char outgoingPasswordLength;
		enum {CONNECT=1, /*PING=2, PING_OPEN_CONNECTIONS=4,*/ /*ADVERTISE_SYSTEM=2*/} actionToTake;
	};

	
	DataStructures::List<BanStruct*> banList;
	DataStructures::List<PluginInterface*> messageHandlerList;
	DataStructures::SingleProducerConsumer<RequestedConnectionStruct> requestedConnectionList;

	
	unsigned int frequencyTable[ 256 ];
	HuffmanEncodingTree *inputTree, *outputTree;
	unsigned int rawBytesSent, rawBytesReceived, compressedBytesSent, compressedBytesReceived;
	
	
	void GenerateSYNCookieRandomNumber( void );
	void SecuredConnectionResponse( const PlayerID playerId );
	void SecuredConnectionConfirmation( RakPeer::RemoteSystemStruct * remoteSystem, char* data );
	bool RunUpdateCycle( void );
	

	struct BufferedCommandStruct
	{
		int numberOfBitsToSend;
		PacketPriority priority;
		PacketReliability reliability;
		char orderingChannel;
		PlayerID playerId;
		bool broadcast;
		RemoteSystemStruct::ConnectMode connectionMode;
		NetworkID networkID;
		bool blockingCommand; 
		char *data;
		enum {BCS_SEND, BCS_CLOSE_CONNECTION, /*BCS_RPC, BCS_RPC_SHIFT,*/ BCS_DO_NOTHING} command;
	};

	
	
	DataStructures::SingleProducerConsumer<BufferedCommandStruct> bufferedCommands;

	bool AllowIncomingConnections(void) const;

	
	
	void SendStaticDataInternal( const PlayerID target, bool performImmediate );
	void PingInternal( const PlayerID target, bool performImmediate );
	bool ValidSendTarget(PlayerID playerId, bool broadcast);
	
	void CloseConnectionInternal( const PlayerID target, bool sendDisconnectionNotification, bool performImmediate, unsigned char orderingChannel );
	void SendBuffered( const char *data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, RemoteSystemStruct::ConnectMode connectionMode );
	bool SendImmediate( char *data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool useCallerDataAllocation, RakNetTimeNS currentTime );
	
	void ClearBufferedCommands(void);
	void ClearRequestedConnectionList(void);
	void AddPacketToProducer(Packet *p);

	
	RPCMap rpcMap; 
	int MTUSize;
	bool trackFrequencyTable;
	int threadSleepTimer;

	SOCKET connectionSocket;
#if defined (_WIN32) && defined(USE_WAIT_FOR_MULTIPLE_EVENTS)
	WSAEVENT recvEvent;
#endif

	
	RakNet::BitStream *replyFromTargetBS;
	PlayerID replyFromTargetPlayer;
	bool replyFromTargetBroadcast;

	
	
	
	
	bool blockOnRPCReply;

	
	RouterInterface *router;

	
#ifndef _RELEASE
	double _maxSendBPS;
	unsigned short _minExtraPing, _extraPingVariance;
#endif

#if !defined(_COMPATIBILITY_1)
	
	big::RSACrypt<RSA_BIT_SIZE> rsacrypt;
	big::u32 publicKeyE;
	RSA_BIT_SIZE publicKeyN;
	bool keysLocallyGenerated, usingSecurity;
	RakNetTime randomNumberExpirationTime;
	unsigned char newRandomNumber[ 20 ], oldRandomNumber[ 20 ];
#endif
    
	
	
	
	bool allowConnectionResponseIPMigration;

	int splitMessageProgressInterval;
	RakNetTime unreliableTimeout;

	
	
	
	SimpleMutex packetTransferMutex;
	DataStructures::SingleProducerConsumer<Packet*> packetSingleProducerConsumer;
	
	DataStructures::Queue<Packet*> packetPool;
};

#endif
