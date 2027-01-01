// by reqtv & larevisegod
#ifndef __TRANSPORT_INTERFACE_H
#define __TRANSPORT_INTERFACE_H

#include "NetworkTypes.h"
#include "Export.h"

#define REMOTE_MAX_TEXT_INPUT 512

class CommandParserInterface;



class RAK_DLL_EXPORT TransportInterface
{
public:
	
	
	
	
	virtual bool Start(unsigned short port, bool serverMode)=0;

	
	virtual void Stop(void)=0;

	
	
	
	
	
	
	virtual void Send( PlayerID playerId, const char *data, ... )=0;

	
	
	virtual void CloseConnection( PlayerID playerId )=0;

	
	
	
	
	
	virtual Packet* Receive( void )=0;

	
	
	virtual void DeallocatePacket( Packet *packet )=0;

	
	
	virtual PlayerID HasNewConnection(void)=0;

	
	
	virtual PlayerID HasLostConnection(void)=0;

	
	
	
	
	virtual CommandParserInterface* GetCommandParser(void)=0;
protected:
};

#endif

