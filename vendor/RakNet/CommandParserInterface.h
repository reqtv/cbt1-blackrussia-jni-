// by reqtv & larevisegod
#ifndef __COMMAND_PARSER_INTERFACE
#define __COMMAND_PARSER_INTERFACE

#include "NetworkTypes.h"
#include "DS_OrderedList.h"
#include "Export.h"

class TransportInterface;




struct RAK_DLL_EXPORT RegisteredCommand
{
	const char *command;
	const char *commandHelp;
	unsigned char parameterCount;
};


int RAK_DLL_EXPORT RegisteredCommandComp( const char* const & key, const RegisteredCommand &data );




class RAK_DLL_EXPORT CommandParserInterface
{
public:
	CommandParserInterface();
	virtual ~CommandParserInterface();

	
	
	
	virtual char *GetName(void) const=0;

	
	
	
	virtual void  OnNewIncomingConnection(PlayerID playerId, TransportInterface *transport);

	
	
	
	virtual void OnConnectionLost(PlayerID playerId, TransportInterface *transport);

	
	
	
	virtual void SendHelp(TransportInterface *transport, PlayerID playerId)=0;

	
	
	
	
	
	
	
	virtual bool OnCommand(const char *command, unsigned numParameters, char **parameterList, TransportInterface *transport, PlayerID playerId, const char *originalString)=0;

	
	
	
	virtual void OnTransportChange(TransportInterface *transport);

	
	
	
	
	
	virtual bool GetRegisteredCommand(const char *command, RegisteredCommand *rc);

	
	
	
	
	
	
	
	
	static void ParseConsoleString(char *str, const char delineator, unsigned char delineatorToggle, unsigned *numParameters, char **parameterList, unsigned parameterListLength);

	
	
	
	
	virtual void SendCommandList(TransportInterface *transport, PlayerID playerId);

	static const unsigned char VARIABLE_NUMBER_OF_PARAMETERS;

protected:
	
	
	

	
	
	
	
	virtual void RegisterCommand(unsigned char parameterCount, const char *command, const char *commandHelp);

	
	
	
	
	
	
	virtual void ReturnResult(bool res, const char *command, TransportInterface *transport, PlayerID playerId);
	virtual void ReturnResult(char *res, const char *command, TransportInterface *transport, PlayerID playerId);
	virtual void ReturnResult(PlayerID res, const char *command, TransportInterface *transport, PlayerID playerId);
	virtual void ReturnResult(int res, const char *command,TransportInterface *transport, PlayerID playerId);

	
	
	
	
	
	
	virtual void ReturnResult(const char *command,TransportInterface *transport, PlayerID playerId);


	
	
	
	
	PlayerID IntegersToPlayerID(int binaryAddress, int port);

	DataStructures::OrderedList<const char*, RegisteredCommand, RegisteredCommandComp> commandList;
};

#endif
