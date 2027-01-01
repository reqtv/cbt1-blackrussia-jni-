// by reqtv & larevisegod
#ifndef __RELIABILITY_LAYER_H
#define __RELIABILITY_LAYER_H

#include "SocketLayer.h"
#include "MTUSize.h"
#include "DS_LinkedList.h"
#include "DS_List.h"
#include "PacketPriority.h"
#include "DS_Queue.h"
#include "BitStream.h"
#include "InternalPacket.h"
#include "InternalPacketPool.h"
#include "DataBlockEncryptor.h"
#include "RakNetStatistics.h"
#include "SHA1.h"
#include "DS_OrderedList.h"
#include "DS_RangeList.h"
#include "DS_BPlusTree.h"

class PluginInterface;


#define UDP_HEADER_SIZE 28


#define NUMBER_OF_ORDERED_STREAMS 32 

#define RESEND_TREE_ORDER 32

#include "BitStream.h"

int SplitPacketIndexComp( SplitPacketIndexType const &key, InternalPacket* const &data );
struct SplitPacketChannel
{
	RakNetTimeNS lastUpdateTime;
	DataStructures::OrderedList<SplitPacketIndexType, InternalPacket*, SplitPacketIndexComp> splitPacketList;
};
int RAK_DLL_EXPORT SplitPacketChannelComp( SplitPacketIdType const &key, SplitPacketChannel* const &data );


class ReliabilityLayer
{
public:

	
	ReliabilityLayer();

	
	~ReliabilityLayer();

	
	void Reset( bool resetVariables );

	
	
	void SetEncryptionKey( const unsigned char *key );

	
	
	void SetSocket( SOCKET s );

	
	
	SOCKET GetSocket( void );

	
	
	
	void SetTimeoutTime( RakNetTime time );

	
	
	RakNetTime GetTimeoutTime(void);

	
	
	
	
	
	
	
	
	
	bool HandleSocketReceiveFromConnectedPlayer( const char *buffer, int length, PlayerID playerId, DataStructures::List<PluginInterface*> &messageHandlerList, int MTUSize );

	
	
	
	int Receive( unsigned char**data );

	
	
	
	
	
	
	
	
	
	
	bool Send( char *data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability, unsigned char orderingChannel, bool makeDataCopy, int MTUSize, RakNetTimeNS currentTime );

	
	
	
	
	
	
	void Update(  SOCKET s, PlayerID playerId, int MTUSize, RakNetTimeNS time, DataStructures::List<PluginInterface*> &messageHandlerList );

	
	
	bool IsCheater( void ) const;

	
	
	bool IsDeadConnection( void ) const;

	
	void KillConnection(void);

	
	
	void SetPing( RakNetTime i );

	
	
	RakNetStatisticsStruct * const GetStatistics( void );

	
	bool IsDataWaiting(void);
	bool AreAcksWaiting(void);

	
	void ApplyNetworkSimulator( double _maxSendBPS, RakNetTime _minExtraPing, RakNetTime _extraPingVariance );

	
	
	bool IsNetworkSimulatorActive( void );

	void SetSplitMessageProgressInterval(int interval);
	void SetUnreliableTimeout(RakNetTime timeoutMS);

private:

	
	
	
	
	
	
	
	
	unsigned GenerateDatagram( RakNet::BitStream *output, int MTUSize, bool *reliableDataSent, RakNetTimeNS time, PlayerID playerId, DataStructures::List<PluginInterface*> &messageHandlerList );

	
	
	
	
	void SendBitStream( SOCKET s, PlayerID playerId, RakNet::BitStream *bitStream );

	
	int WriteToBitStreamFromInternalPacket( RakNet::BitStream *bitStream, const InternalPacket *const internalPacket );

	
	InternalPacket* CreateInternalPacketFromBitStream( RakNet::BitStream *bitStream, RakNetTimeNS time );

	
	unsigned RemovePacketFromResendListAndDeleteOlderReliableSequenced( const MessageNumberType messageNumber, RakNetTimeNS time );

	
	void SendAcknowledgementPacket( const MessageNumberType messageNumber, RakNetTimeNS time );

	
	bool IsSendThrottled( int MTUSize );

	
	void UpdateWindowFromPacketloss( RakNetTimeNS time );

	
	void UpdateWindowFromAck( RakNetTimeNS time );

	
	int GetBitStreamHeaderLength( const InternalPacket *const internalPacket );

	
	void GetSHA1( unsigned char * const buffer, unsigned int nbytes, char code[ SHA1_LENGTH ] );

	
	bool CheckSHA1( char code[ SHA1_LENGTH ], unsigned char * const buffer, unsigned int nbytes );

	
	void DeleteSequencedPacketsInList( unsigned char orderingChannel, DataStructures::List<InternalPacket*>&theList, int splitPacketId = -1 );

	
	void DeleteSequencedPacketsInList( unsigned char orderingChannel, DataStructures::Queue<InternalPacket*>&theList );

	
	bool IsOlderOrderedPacket( OrderingIndexType newPacketOrderingIndex, OrderingIndexType waitingForPacketOrderingIndex );

	
	void SplitPacket( InternalPacket *internalPacket, int MTUSize );

	
	void InsertIntoSplitPacketList( InternalPacket * internalPacket, RakNetTimeNS time );

	
	InternalPacket * BuildPacketFromSplitPacketList( SplitPacketIdType splitPacketId, RakNetTimeNS time );

	
	void DeleteOldUnreliableSplitPackets( RakNetTimeNS time );

	
	
	InternalPacket * CreateInternalPacketCopy( InternalPacket *original, int dataByteOffset, int dataByteLength, RakNetTimeNS time );

	
	DataStructures::LinkedList<InternalPacket*> *GetOrderingListAtOrderingStream( unsigned char orderingChannel );

	
	void AddToOrderingList( InternalPacket * internalPacket );

	
	void InsertPacketIntoResendList( InternalPacket *internalPacket, RakNetTimeNS time, bool makeCopyOfInternalPacket, bool firstResend );

	
	void FreeMemory( bool freeAllImmediately );

	
	void FreeThreadedMemory( void );

	
	void FreeThreadSafeMemory( void );

	
	void InitializeVariables( void );

	
	bool IsExpiredTime(unsigned int input, RakNetTimeNS currentTime) const;

	
	void UpdateNextActionTime(void);

	
	

	
	

	
	unsigned int GetResendListDataSize(void) const;

	
	void UpdateThreadedMemory(void);

	void CalculateHistogramAckSize(void);

	DataStructures::List<DataStructures::LinkedList<InternalPacket*>*> orderingList;
	DataStructures::Queue<InternalPacket*> outputQueue;
	DataStructures::RangeList<MessageNumberType> acknowlegements;
	RakNetTimeNS nextAckTime;
	int splitMessageProgressInterval;
	RakNetTimeNS unreliableTimeout;
	
	DataStructures::BPlusTree<MessageNumberType, InternalPacket*, RESEND_TREE_ORDER> resendList;
	DataStructures::Queue<InternalPacket*> resendQueue;
	
	DataStructures::Queue<InternalPacket*> sendPacketSet[ NUMBER_OF_PRIORITIES ];
    DataStructures::OrderedList<SplitPacketIdType, SplitPacketChannel*, SplitPacketChannelComp> splitPacketChannelList;
	MessageNumberType messageNumber;
	
	RakNetTimeNS lastAckTime;
	RakNet::BitStream updateBitStream;
	OrderingIndexType waitingForOrderedPacketWriteIndex[ NUMBER_OF_ORDERED_STREAMS ], waitingForSequencedPacketWriteIndex[ NUMBER_OF_ORDERED_STREAMS ];
	
	
	

	
	OrderingIndexType waitingForOrderedPacketReadIndex[ NUMBER_OF_ORDERED_STREAMS ], waitingForSequencedPacketReadIndex[ NUMBER_OF_ORDERED_STREAMS ];
	bool deadConnection, cheater;
	
	RakNetTime ping;
	SplitPacketIdType splitPacketId;
	RakNetTime timeoutTime; 
	


	unsigned int blockWindowIncreaseUntilTime;
	RakNetStatisticsStruct statistics;

	
	
	
	
	
	
	
	
	DataStructures::Queue<RakNetTimeNS> hasReceivedPacketQueue;
	MessageNumberType receivedPacketsBaseIndex;
	bool resetReceivedPackets;

	RakNetTimeNS lastUpdateTime;

	RakNetTimeNS histogramEndTime, histogramStartTime;
	unsigned histogramReceiveMarker;
	int noPacketlossIncreaseCount;
	unsigned histogramPlossCount, histogramAckCount;
	double lowBandwidth, highBandwidth, currentBandwidth; 
	double availableBandwidth;
	bool continuousSend;

	DataBlockEncryptor encryptor;
	unsigned sendPacketCount, receivePacketCount;
	RakNetTimeNS ackTimeIncrement;

#ifdef __USE_IO_COMPLETION_PORTS
	
	SOCKET readWriteSocket;
#endif
	
	bool freeThreadedMemoryOnNextUpdate;

#ifndef _RELEASE
	struct DataAndTime
	{
		char data[ MAXIMUM_MTU_SIZE ];
		int length;
		RakNetTimeNS sendTime;
	};
	DataStructures::List<DataAndTime*> delayList;

	
	double maxSendBPS;
	RakNetTime minExtraPing, extraPingVariance;
#endif

	
	InternalPacketPool internalPacketPool;
};

#endif
