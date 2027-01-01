// by reqtv & larevisegod
#ifndef __PACKET_PRIORITY_H
#define __PACKET_PRIORITY_H 


enum PacketPriority
{
	SYSTEM_PRIORITY,   
	HIGH_PRIORITY,   
	MEDIUM_PRIORITY,   
	LOW_PRIORITY,   
	NUMBER_OF_PRIORITIES
};



enum PacketReliability
{
	UNRELIABLE = 6,   
	UNRELIABLE_SEQUENCED,  
	RELIABLE,   
	RELIABLE_ORDERED,   
	RELIABLE_SEQUENCED 
};

#endif
