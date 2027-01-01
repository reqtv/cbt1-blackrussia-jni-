// by reqtv & larevisegod
#ifndef __CONSOLE_SERVER_H
#define __CONSOLE_SERVER_H

class TransportInterface;
class CommandParserInterface;

#include "DS_List.h"
#include "NetworkTypes.h"
#include "Export.h"






class RAK_DLL_EXPORT ConsoleServer
{
public:
	ConsoleServer();
	~ConsoleServer();

	
	
	
	void SetTransportProvider(TransportInterface *transportInterface, unsigned short port);

	
	
	void AddCommandParser(CommandParserInterface *commandParserInterface);

	
	
	void RemoveCommandParser(CommandParserInterface *commandParserInterface);

	
	
	void Update(void);
protected:
	void ListParsers(PlayerID playerId);
	TransportInterface *transport;
	DataStructures::List<CommandParserInterface *> commandParserList;
	char* password[256];
};

#endif
