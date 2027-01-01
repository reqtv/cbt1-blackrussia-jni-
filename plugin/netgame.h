// by reqtv & larevisegod
#pragma once

#include "vendor/RakNet/RakNetworkFactory.h"
#include "vendor/RakNet/RakClient.h"
#include "vendor/RakNet/NetworkTypes.h"
#include "vendor/RakNet/PacketEnumerations.h"
#include "vendor/RakNet/SAMP/SAMPRPC.h"

#include "game/chat.h"
#include <atomic>

#include "pools/playerpool.h"

#define GAMESTATE_WAIT_CONNECT	9
#define GAMESTATE_CONNECTING	13
#define GAMESTATE_AWAIT_JOIN	15
#define GAMESTATE_CONNECTED 	14
#define GAMESTATE_RESTARTING	18
#define GAMESTATE_NONE 			0
#define GAMESTATE_DISCONNECTED	4

class CNetGame
{
public:
	static std::atomic<uint16_t> m_nLastSAMPDialogID;
	static std::atomic<uint16_t> m_nMyPlayerID;
public:
	static CPlayerPool* GetPlayerPool();

	static void ProcessNetwork();
	static void SetGameState(int state);
	static int GetGameState();
	static bool SetServerEndpoint(const char* host, uint16_t port);
	static const char* GetServerHost();
	static uint16_t GetServerPort();
	static const char* GetServerName();
	static void CancelReconnect();

	static void Packet_CustomRPC(Packet* pkt);
	
	static void Packet_AuthKey(Packet* pkt);
	static void Packet_ConnectionLost(Packet* pkt);
	static void Packet_ConnectionSucceeded(Packet* pkt);
	
	static void Packet_TurnLightsSync(Packet* pkt);
	static void ApplyTurnLightsSync(uint16_t vehicleId, uint8_t mode);
	static void ApplyLocalTurnLights(uint16_t vehicleId, uint8_t mode);
	static void ApplyRemoteTurnLights(uint16_t vehicleId, uint8_t mode);
	static void Packet_TrailerSync(Packet* pkt);

	static bool QueueDialogResponse(RakNet::BitStream& response);
	static bool QueueJsonData(int guiId, const char* data, uint32_t length);
	static void ResetGuiSession(bool active = false);
	static bool SendJsonData(int guiId, const char* data, uint32_t length);
	
	static void Packet_GUI(Packet* pkt);
	static bool DeliverJavaGuiJson(int guiId, const char* json);

	
	static void SetVehicleModel(uint16_t vehicleId, int modelId);
	static void SetCurrentVehicle(uint16_t vehicleId);
	static void SendNitro(uint8_t pressed);
	static void SendReload();
	
	static bool ReloadLocalWeapon(bool onlyIfEmpty = false);
	static void ReloadTick();   

	
	static void RegisterPickupRpc(uint32_t id, float x, float y, float z);
	static void UnregisterPickupRpc(uint32_t id);
	static void PickupsTick();
	static void UpdateLocalPositionFromSync(float x, float y, float z);
};
