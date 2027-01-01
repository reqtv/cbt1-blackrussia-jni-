// by reqtv & larevisegod
#include "playerpool.h"
#include "../../plugin.h"
#include "../../xorstr.h"

CRemotePlayer* CPlayerPool::GetAt(uint16_t id)
{
	if (id >= 1504) {
		return nullptr;
	}
	static uintptr_t getAt = 0;
	if (!getAt) {
		getAt = CGameAPI::GetBase(xorstr("Native::GetPlayerAt"));
	}
	if (!getAt) {
		return nullptr;
	}
	return reinterpret_cast<CRemotePlayer*(*)(void*, uint16_t)>(getAt)(this, id);
}
