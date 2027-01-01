// by reqtv & larevisegod
#ifndef __SIMPLE_TCP_SERVER
#define __SIMPLE_TCP_SERVER

#ifdef _COMPATIBILITY_1
#include "Compatibility1Includes.h"
#elif defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

typedef int SOCKET;
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#endif

#include "DS_List.h"
#include "NetworkTypes.h"
#include "SingleProducerConsumer.h"
#include "Export.h"

struct RemoteClient;



class RAK_DLL_EXPORT SimpleTCPServer
{
public:
	SimpleTCPServer();
	~SimpleTCPServer();

	
	bool Start(unsigned short port);

	
	void Stop(void);

	
	void Send( const char *data, unsigned length, PlayerID playerId );

	
	Packet* Receive( void );

	
	void CloseConnection( PlayerID playerId );

	
	void DeallocatePacket( Packet *packet );

	
	PlayerID HasNewConnection(void);

	
	PlayerID HasLostConnection(void);
protected:

	bool isStarted, threadRunning;
	SOCKET listenSocket;

	DataStructures::List<RemoteClient*> remoteClients;
	DataStructures::SingleProducerConsumer<Packet> outgoingMessages, incomingMessages;
	DataStructures::SingleProducerConsumer<PlayerID> newConnections, lostConnections, requestedCloseConnections;

#ifdef _WIN32
	HANDLE threadHandle;
	friend unsigned __stdcall UpdateTCPServerLoop( LPVOID arguments );
#else
	pthread_t threadHandle;
	friend void* UpdateTCPServerLoop( void* arguments );
#endif

	void DeleteRemoteClient(RemoteClient *remoteClient, fd_set *exceptionFD);
};


struct RemoteClient
{
	SOCKET socket;
	PlayerID playerId;
};

#endif
