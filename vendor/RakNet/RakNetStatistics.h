// by reqtv & larevisegod
#ifndef __RAK_NET_STATISTICS_H
#define __RAK_NET_STATISTICS_H

#include "PacketPriority.h"
#include "Export.h"
#include "NetworkTypes.h"




struct RAK_DLL_EXPORT RakNetStatisticsStruct
{
	
	unsigned messageSendBuffer[ NUMBER_OF_PRIORITIES ];
	
	unsigned messagesSent[ NUMBER_OF_PRIORITIES ];
	
	unsigned messageDataBitsSent[ NUMBER_OF_PRIORITIES ];
	
	unsigned messageTotalBitsSent[ NUMBER_OF_PRIORITIES ];
	
	
	unsigned packetsContainingOnlyAcknowlegements;
	
	unsigned acknowlegementsSent;
	
	unsigned acknowlegementsPending;
	
	unsigned acknowlegementBitsSent;
	
	
	unsigned packetsContainingOnlyAcknowlegementsAndResends;
	
	
	unsigned messageResends;
	
	unsigned messageDataBitsResent;
	
	unsigned messagesTotalBitsResent;
	
	unsigned messagesOnResendQueue;
	
	
	unsigned numberOfUnsplitMessages;
	
	unsigned numberOfSplitMessages;
	
	unsigned totalSplits;
	
	
	unsigned packetsSent;
	
	
	unsigned encryptionBitsSent;
	
	unsigned totalBitsSent;
	
	
	unsigned sequencedMessagesOutOfOrder;
	
	unsigned sequencedMessagesInOrder;
	
	
	unsigned orderedMessagesOutOfOrder;
	
	unsigned orderedMessagesInOrder;
	
	
	unsigned packetsReceived;
	
	unsigned packetsWithBadCRCReceived;
	
	unsigned bitsReceived;
	
	unsigned bitsWithBadCRCReceived;
	
	unsigned acknowlegementsReceived;
	
	unsigned duplicateAcknowlegementsReceived;
	
	unsigned messagesReceived;
	
	unsigned invalidMessagesReceived;
	
	unsigned duplicateMessagesReceived;
	
	unsigned messagesWaitingForReassembly;
	
	unsigned internalOutputQueueSize;
	
	double bitsPerSecond;
	
	RakNetTime connectionStartTime;

	RakNetStatisticsStruct operator +=(const RakNetStatisticsStruct& other)
	{
		unsigned i;
		for (i=0; i < NUMBER_OF_PRIORITIES; i++)
		{
			messageSendBuffer[i]+=other.messageSendBuffer[i];
			messagesSent[i]+=other.messagesSent[i];
			messageDataBitsSent[i]+=other.messageDataBitsSent[i];
			messageTotalBitsSent[i]+=other.messageTotalBitsSent[i];
		}

		packetsContainingOnlyAcknowlegements+=other.packetsContainingOnlyAcknowlegements;
		acknowlegementsSent+=other.packetsContainingOnlyAcknowlegements;
		acknowlegementsPending+=other.acknowlegementsPending;
		acknowlegementBitsSent+=other.acknowlegementBitsSent;
		packetsContainingOnlyAcknowlegementsAndResends+=other.packetsContainingOnlyAcknowlegementsAndResends;
		messageResends+=other.messageResends;
		messageDataBitsResent+=other.messageDataBitsResent;
		messagesTotalBitsResent+=other.messagesTotalBitsResent;
		messagesOnResendQueue+=other.messagesOnResendQueue;
		numberOfUnsplitMessages+=other.numberOfUnsplitMessages;
		numberOfSplitMessages+=other.numberOfSplitMessages;
		totalSplits+=other.totalSplits;
		packetsSent+=other.packetsSent;
		encryptionBitsSent+=other.encryptionBitsSent;
		totalBitsSent+=other.totalBitsSent;
		sequencedMessagesOutOfOrder+=other.sequencedMessagesOutOfOrder;
		sequencedMessagesInOrder+=other.sequencedMessagesInOrder;
		orderedMessagesOutOfOrder+=other.orderedMessagesOutOfOrder;
		orderedMessagesInOrder+=other.orderedMessagesInOrder;
		packetsReceived+=other.packetsReceived;
		packetsWithBadCRCReceived+=other.packetsWithBadCRCReceived;
		bitsReceived+=other.bitsReceived;
		bitsWithBadCRCReceived+=other.bitsWithBadCRCReceived;
		acknowlegementsReceived+=other.acknowlegementsReceived;
		duplicateAcknowlegementsReceived+=other.duplicateAcknowlegementsReceived;
		messagesReceived+=other.messagesReceived;
		invalidMessagesReceived+=other.invalidMessagesReceived;
		duplicateMessagesReceived+=other.duplicateMessagesReceived;
		messagesWaitingForReassembly+=other.messagesWaitingForReassembly;
		internalOutputQueueSize+=other.internalOutputQueueSize;

		return *this;
	}
};








void StatisticsToString( RakNetStatisticsStruct *s, char *buffer, int verbosityLevel );

#endif
