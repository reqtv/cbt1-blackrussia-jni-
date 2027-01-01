// by reqtv & larevisegod
#ifndef __PLUGIN_INTERFACE_H
#define __PLUGIN_INTERFACE_H

class RakPeerInterface;
struct Packet;
struct InternalPacket;

enum PluginReceiveResult
{
	
	RR_STOP_PROCESSING_AND_DEALLOCATE=0,

	
	RR_CONTINUE_PROCESSING,

	
	RR_STOP_PROCESSING,
};

#include "NetworkTypes.h"
#include "Export.h"












class RAK_DLL_EXPORT PluginInterface
{
public:
	
	
	virtual void OnAttach(RakPeerInterface *peer);

	
	
	virtual void OnDetach(RakPeerInterface *peer);

	
	
	virtual void OnInitialize(RakPeerInterface *peer);

	
	
	virtual void Update(RakPeerInterface *peer);

	
	
	
	
	virtual PluginReceiveResult OnReceive(RakPeerInterface *peer, Packet *packet);

	
	
	virtual void OnDisconnect(RakPeerInterface *peer);

	
	
	
	virtual void OnCloseConnection(RakPeerInterface *peer, PlayerID playerId);

	
	
	
	
	virtual void OnDirectSocketSend(const char *data, const unsigned bitsUsed, PlayerID remoteSystemID);
	
	
	
	
	
	virtual void OnDirectSocketReceive(const char *data, const unsigned bitsUsed, PlayerID remoteSystemID);
	
	
	
	
	
	
	
	virtual void OnInternalPacket(InternalPacket *internalPacket, unsigned frameNumber, PlayerID remoteSystemID, RakNetTime time, bool isSend);
};

#endif

