// by reqtv & larevisegod
#ifndef __LOG_COMMAND_PARSER
#define __LOG_COMMAND_PARSER

class RakPeerInterface;

#include "CommandParserInterface.h"
#include "Export.h"


class RAK_DLL_EXPORT LogCommandParser : public CommandParserInterface
{
public:
	LogCommandParser();
	~LogCommandParser();

	
	
	
	
	
	
	
	bool OnCommand(const char *command, unsigned numParameters, char **parameterList, TransportInterface *transport, PlayerID playerId, const char *originalString);

	
	
	
	char *GetName(void) const;

	
	
	
	void SendHelp(TransportInterface *transport, PlayerID playerId);

	
	
	
	void AddChannel(const char *channelName);

	
	
	
	
	void WriteLog(const char *channelName, const char *format, ...);

	
	
	
	void OnNewIncomingConnection(PlayerID playerId, TransportInterface *transport);

	
	
	
	void OnConnectionLost(PlayerID playerId, TransportInterface *transport);

	
	
	
	void OnTransportChange(TransportInterface *transport);
protected:
	
	
	
	void PrintChannels(PlayerID playerId, TransportInterface *transport) const;

	
	
	
	unsigned Unsubscribe(PlayerID playerId, const char *channelName);

	
	
	
	unsigned Subscribe(PlayerID playerId, const char *channelName);

	
	
	unsigned GetChannelIndexFromName(const char *channelName);

	
	struct PlayerIDAndChannel
	{
		
		PlayerID playerId;

		
		unsigned channels;
	};

	
	DataStructures::List<PlayerIDAndChannel> remoteUsers;

	
	const char *channelNames[32];

	
	TransportInterface *trans;
};

#endif
