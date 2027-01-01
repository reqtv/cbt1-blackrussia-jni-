// by reqtv & larevisegod
#ifndef __RAKNET_COMMAND_PARSER
#define __RAKNET_COMMAND_PARSER

#include "CommandParserInterface.h"
#include "Export.h"
class RakPeerInterface;


class RAK_DLL_EXPORT RakNetCommandParser : public CommandParserInterface
{
public:
	RakNetCommandParser();
	~RakNetCommandParser();

	
	
	
	
	
	
	
	bool OnCommand(const char *command, unsigned numParameters, char **parameterList, TransportInterface *transport, PlayerID playerId, const char *originalString);

	
	
	
	char *GetName(void) const;

	
	
	
	void SendHelp(TransportInterface *transport, PlayerID playerId);

	
	
	void SetRakPeerInterface(RakPeerInterface *rakPeer);
protected:

	
	RakPeerInterface *peer;
};

#endif
