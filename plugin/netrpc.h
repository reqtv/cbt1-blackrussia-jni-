// by reqtv & larevisegod
#pragma once

#include "vendor/RakNet/RakNetworkFactory.h"
#include "vendor/RakNet/RakClient.h"
#include "vendor/RakNet/SAMP/SAMPRPC.h"

void RegisterRPCs(RakClientInterface* pInterface);


void OrApplyVehicleNitro(const RPCParameters* tmpl, uint16_t vehicleId, uint8_t level);

uint8_t OrNitroLevelFromComponent(uint32_t componentId);


void InteractionProbeTick();
void OrPendingChatTick();
void OrForcePlayerControllable();
void OrShowFailureChat(const char* text);

