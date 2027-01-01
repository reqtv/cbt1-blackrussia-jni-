// by reqtv & larevisegod
#ifndef __TELNET_TRANSPORT
#define __TELNET_TRANSPORT

#include "TransportInterface.h"
#include "DS_List.h"
#include "Export.h"
class TCPInterface;
struct TelnetClient;





class RAK_DLL_EXPORT TelnetTransport : public TransportInterface
{
public:
	TelnetTransport();
	~TelnetTransport();
	bool Start(unsigned short port, bool serverMode);
	void Stop(void);
	void Send( PlayerID playerId, const char *data, ... );
	void CloseConnection( PlayerID playerId );
	Packet* Receive( void );
	void DeallocatePacket( Packet *packet );
	PlayerID HasNewConnection(void);
	PlayerID HasLostConnection(void);
	CommandParserInterface* GetCommandParser(void);
protected:

	struct TelnetClient
	{
		PlayerID playerId;
		char textInput[REMOTE_MAX_TEXT_INPUT];
		unsigned cursorPosition;
	};

	TCPInterface *tcpInterface;
	void AutoAllocate(void);
	bool ReassembleLine(TelnetTransport::TelnetClient* telnetClient, unsigned char c);

	
	DataStructures::List<TelnetClient*> remoteClients;
};

#endif
