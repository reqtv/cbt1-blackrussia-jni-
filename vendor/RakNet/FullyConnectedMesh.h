// by reqtv & larevisegod
#ifndef __FULLY_CONNECTED_MESH_H
#define __FULLY_CONNECTED_MESH_H

class RakPeerInterface;
#include "PluginInterface.h"







class FullyConnectedMesh : public PluginInterface
{
public:
	FullyConnectedMesh();
	virtual ~FullyConnectedMesh();

	
	
	
	
 	void Initialize(const char *password);

	
	
	
	virtual void OnDisconnect(RakPeerInterface *peer);
	virtual void Update(RakPeerInterface *peer);
	virtual PluginReceiveResult OnReceive(RakPeerInterface *peer, Packet *packet);
	

protected:
	char *pw;
};

#endif
