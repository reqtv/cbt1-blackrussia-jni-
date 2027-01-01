// by reqtv & larevisegod
#include "hud_buttons.h"
#include "crash_guard.h"
#include "plugin.h"
#include "xorstr.h"
#include "plugin/netgame.h"
#include "client_config.h"
#include "game/chat.h"
#include "vendor/Dobby/include/dobby.h"

#include <android/log.h>
#include <atomic>
#include <cstdint>
#include <ctime>

namespace
{
constexpr uint32_t kNitroId  = ClientConfig::HudNitroId;   
constexpr uint32_t kReloadId = ClientConfig::HudReloadId;  

void (*orig_SetPressed)(uintptr_t mgr, uint32_t id, bool pressed) = nullptr;

struct Ev { uint32_t id; bool pressed; };
std::atomic<bool> g_nitroDown{false};
std::atomic<bool> g_reloadDown{false};
std::atomic<int64_t> g_pressMs{0}, g_nativeMs{0}, g_lastReloadMs{0};
std::atomic<int64_t> g_dbgUntilMs{0};
int64_t NowMs() { timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return int64_t(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000; }

bool InGame() { return CNetGame::GetGameState() == GAMESTATE_CONNECTED; }

void NitroRun(void* a)
{
    const bool pressed = static_cast<Ev*>(a)->pressed;
    if (g_nitroDown.load() == pressed) return;       
    if (pressed && !InGame()) return;
    g_nitroDown.store(pressed);
    if (ClientConfig::HudNitroSendCustomRpc) CNetGame::SendNitro(pressed ? 1 : 0);
}


void ReloadRun(void* a)
{
    const bool pressed = static_cast<Ev*>(a)->pressed;
    if (g_reloadDown.load() == pressed) return;
    g_reloadDown.store(pressed);
    if (!pressed || !InGame()) return;
    g_pressMs.store(NowMs());                        
}

void DoLocalReload(void*)
{
    const int64_t now = NowMs();
    if (now - g_lastReloadMs.load() < 1000) return;
    g_lastReloadMs.store(now);
    const bool reloaded = CNetGame::ReloadLocalWeapon(false);
    
    if (reloaded && ClientConfig::HudReloadSendCustomRpc) CNetGame::SendReload();
}




#if defined(__aarch64__)
constexpr size_t kWidgetState = 0x78;
#else
constexpr size_t kWidgetState = 0x54;
#endif
void (*orig_WidgetUpdate)(uintptr_t self) = nullptr;
std::atomic<uintptr_t> g_widget{0};
std::atomic<uintptr_t> g_widgetVptr{0};
std::atomic<uint32_t> g_widgetSeen{0};
std::atomic<uint32_t> g_frame{0};

void hook_WidgetUpdate(uintptr_t self)
{
    if (self) {
        g_widgetVptr.store(*reinterpret_cast<uintptr_t*>(self));
        g_widget.store(self);
        g_widgetSeen.store(g_frame.load());
    }
    if (orig_WidgetUpdate) orig_WidgetUpdate(self);
}

void WidgetPoll(void*)
{
    static int s_prev = 0;
    const uintptr_t w = g_widget.load();
    if (!w) { s_prev = 0; return; }
    
    if ((uint32_t)(g_frame.load() - g_widgetSeen.load()) > 30 || *reinterpret_cast<uintptr_t*>(w) != g_widgetVptr.load()) {
        g_widget.store(0); s_prev = 0; return;
    }
    const int st = *reinterpret_cast<volatile int*>(w + kWidgetState);
    if (st == 2 && s_prev != 2 && InGame()) g_pressMs.store(NowMs());   
    s_prev = st;
}

void hook_SetPressed(uintptr_t mgr, uint32_t id, bool pressed)
{
    orig_SetPressed(mgr, id, pressed);               
    if (ClientConfig::HudLogAllButtons)
        CrashGuard::BRLog(ANDROID_LOG_INFO, "BRPlugin", "HudButtons: id=%u pressed=%d", id, pressed ? 1 : 0);
    const bool isReload = (id == kReloadId) || (ClientConfig::HudReloadIdAlt != 0 && id == ClientConfig::HudReloadIdAlt);
    if (id != kNitroId && !isReload) return;
    g_dbgUntilMs.store(NowMs() + 600);
    Ev e { id, pressed };
    if (id == kNitroId)  CrashGuard::RunFeature(CrashGuard::FEAT_NITRO,  NitroRun,  &e);
    else                 CrashGuard::RunFeature(CrashGuard::FEAT_RELOAD, ReloadRun, &e);
}
}

namespace HudButtons
{
void OnNativeReloadRpc()
{
    g_nativeMs.store(NowMs());
    CrashGuard::RunFeature(CrashGuard::FEAT_RELOAD, DoLocalReload, nullptr);
}

void Tick()
{
    g_frame.fetch_add(1);
    CrashGuard::RunFeature(CrashGuard::FEAT_RELOAD, WidgetPoll, nullptr);
    const int64_t p = g_pressMs.load();
    if (!p) return;
    const int64_t now = NowMs();
    if (now - p < 400) return;
    g_pressMs.store(0);
    if (g_nativeMs.load() >= p) return;              
    CrashGuard::RunFeature(CrashGuard::FEAT_RELOAD, DoLocalReload, nullptr);   
}

bool DebugWindowActive() { return ClientConfig::HudLogNativeRpc && NowMs() < g_dbgUntilMs.load(); }








static bool (*orig_NeedsReload)(void*) = nullptr;
static uintptr_t g_pedUpdateRet = 0;

static bool hook_NeedsReload(void* elem)
{
    const bool r = orig_NeedsReload ? orig_NeedsReload(elem) : false;
    if (!r || !ClientConfig::NoAutoReloadWhileClip || !elem) return r;
    const uintptr_t ra = reinterpret_cast<uintptr_t>(__builtin_return_address(0)) & ~static_cast<uintptr_t>(1);
    if (ra != g_pedUpdateRet) return r;
    uint8_t* w = static_cast<uint8_t*>(elem);
    const uint32_t clip = *reinterpret_cast<uint32_t*>(w + 8);
    if (clip == 0) return r;
    uint32_t* st = reinterpret_cast<uint32_t*>(w + 4);
    if (*st == 3 || *st == 6 || *st == 7) *st = 2;
    return false;
}

bool Install()
{
    bool any = false;
    {
        const uintptr_t nr = CGameAPI::GetBase(xorstr("CWeapon::NeedsReload"));
        const uintptr_t base = CGameAPI::GetBase(xorstr("CWeapon::NeedsReload")) ? CGameAPI::m_address : 0;
#if defined(__aarch64__)
        g_pedUpdateRet = base ? base + 0x16C9ED0 : 0;
#else
        g_pedUpdateRet = base ? (base + 0xE5DC56) & ~static_cast<uintptr_t>(1) : 0;
#endif
        if (nr && g_pedUpdateRet && CGameAPI::IsEngineRange(nr, 4, true)) {
            if (DobbyHook(reinterpret_cast<void*>(nr), reinterpret_cast<void*>(&hook_NeedsReload),
                          reinterpret_cast<void**>(&orig_NeedsReload)) == RS_SUCCESS && orig_NeedsReload) {
                any = true;
                CrashGuard::BRLog(ANDROID_LOG_INFO, "BRPlugin", "HudButtons: NeedsReload hooked (нет авто-перезарядки при непустой обойме)");
            } else orig_NeedsReload = nullptr;
        }
    }
    const uintptr_t w = CGameAPI::GetBase(xorstr("CWidgetButtonReloadGun::Update"));
    if (w && CGameAPI::IsEngineRange(w, 4, true)) {
        if (DobbyHook(reinterpret_cast<void*>(w), reinterpret_cast<void*>(&hook_WidgetUpdate),
                      reinterpret_cast<void**>(&orig_WidgetUpdate)) == RS_SUCCESS && orig_WidgetUpdate) {
            any = true;
            CrashGuard::BRLog(ANDROID_LOG_INFO, "BRPlugin", "HudButtons: ReloadGun widget hooked");
        } else orig_WidgetUpdate = nullptr;
    }
    const uintptr_t addr = CGameAPI::GetBase(xorstr("CHudControls::SetPressed"));
    if (addr && CGameAPI::IsEngineRange(addr, 4, true)) {
        if (DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_SetPressed),
                      reinterpret_cast<void**>(&orig_SetPressed)) == RS_SUCCESS && orig_SetPressed) {
            any = true;
            CrashGuard::BRLog(ANDROID_LOG_INFO, "BRPlugin", "HudButtons: SetPressed hooked");
        } else orig_SetPressed = nullptr;
    }
    return any;
}
}
