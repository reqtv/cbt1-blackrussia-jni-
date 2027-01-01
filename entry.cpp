// by reqtv & larevisegod
#include "entry.h"
#include "xorstr.h"
#include "api_patch.h"
#include "game/crash_guard.h"
#include "game/hud_buttons.h"
#include "game/gui_event_logger.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdarg>
#include <cstdio>
#include <sys/stat.h>
#include <sys/mman.h>

#ifndef DIAG_MODE
#define DIAG_MODE 0
#endif
#ifndef CAPTURE_LOGS
#define CAPTURE_LOGS 0
#endif
static volatile int g_hooks_ready = 0;
static volatile int g_init_done = 0;
static volatile int g_game_systems_ready = 0;
static bool DecryptedImageReady();

JavaVM* g_jvm = nullptr;
jclass g_jsonTransportClass = nullptr;
jmethodID g_errorDialogMethod = nullptr;
jmethodID g_onJsonDataMethod = nullptr; 
jclass g_jniLibClass = nullptr;
jmethodID g_deliverJsonMethod = nullptr;
jclass g_jsonObjectClass = nullptr;
jmethodID g_jsonObjectCtor = nullptr;

namespace
{
void StartupError(const char* message)
{
    CrashGuard::FullLog("STARTUP ERROR: %s", message ? message : "(null)");
    if (!g_jvm || !g_jsonTransportClass || !g_errorDialogMethod) return;
    JNIEnv* env = nullptr;
    bool attached = false;
    if (g_jvm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) == JNI_EDETACHED) {
        if (g_jvm->AttachCurrentThread(&env, nullptr) != JNI_OK) return;
        attached = true;
    }
    if (env) {
        jstring text = env->NewStringUTF(message);
        if (text) {
            env->CallStaticVoidMethod(g_jsonTransportClass, g_errorDialogMethod, text);
            env->DeleteLocalRef(text);
        }
        if (env->ExceptionCheck()) env->ExceptionClear();
    }
    if (attached) g_jvm->DetachCurrentThread();
}
}


namespace
{
typedef int (*AndroidLogWriteFn)(int, const char*, const char*);
typedef int (*AndroidLogPrintFn)(int, const char*, const char*, ...);
AndroidLogWriteFn g_origAndroidLogWrite = nullptr;
AndroidLogPrintFn g_origAndroidLogPrint = nullptr;

void DebugRawWrite(const char* path, const char* text)
{
    if (!path || !text) return;
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0) return;
    ssize_t ignored = write(fd, text, strlen(text));
    (void)ignored;
    close(fd);
}

void CaptureAndroidLog(int prio, const char* tag, const char* text)
{
    if (!text) return;
    if (strstr(text, "GameStateSystem::Init") != nullptr) g_game_systems_ready = 1;
    if (!tag) tag = "(null)";
    const char* path = "/storage/emulated/0/Android/media/com.br.cbt/br_androidlog.log";
    struct stat st {};
    if (stat(path, &st) == 0 && st.st_size > 8 * 1024 * 1024) return;
    char line[2048];
    int n = snprintf(line, sizeof(line), "[%d][%d][%s] %s\n", (int)getpid(), prio, tag, text);
    if (n <= 0) return;
    if ((size_t)n >= sizeof(line)) n = (int)sizeof(line) - 1;
    DebugRawWrite(path, line);
}

int hook_android_log_write(int prio, const char* tag, const char* text)
{
    CaptureAndroidLog(prio, tag, text);
    if (g_origAndroidLogWrite) return g_origAndroidLogWrite(prio, tag, text);
    return 0;
}

int hook_android_log_print(int prio, const char* tag, const char* fmt, ...)
{
    char buf[1600];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt ? fmt : "(null)", ap);
    va_end(ap);
    CaptureAndroidLog(prio, tag, buf);
    if (g_origAndroidLogPrint) return g_origAndroidLogPrint(prio, tag, "%s", buf);
    return (int)strlen(buf);
}

void InstallLogHooks()
{
    const char* path = "/storage/emulated/0/Android/media/com.br.cbt/br_androidlog.log";
    DebugRawWrite(path, "=== InstallLogHooks ===\n");
    void* w = dlsym(RTLD_DEFAULT, "__android_log_write");
    void* p = dlsym(RTLD_DEFAULT, "__android_log_print");
    char line[256];
    int stw = -1, stp = -1;
    if (w) stw = DobbyHook(w, reinterpret_cast<void*>(&hook_android_log_write), reinterpret_cast<void**>(&g_origAndroidLogWrite));
    if (p) stp = DobbyHook(p, reinterpret_cast<void*>(&hook_android_log_print), reinterpret_cast<void**>(&g_origAndroidLogPrint));
    snprintf(line, sizeof(line), "hook write=%p st=%d orig=%p; print=%p st=%d orig=%p\n", w, stw, (void*)g_origAndroidLogWrite, p, stp, (void*)g_origAndroidLogPrint);
    DebugRawWrite(path, line);
}

typedef void (*BhInitFn)(void*, void*);
BhInitFn g_origBhInit = nullptr;
void hook_bh_protect_init(void* env, void* ctx)
{
    CrashGuard::FullLog("BH-PROTECT init BYPASSED env=%p ctx=%p", env, ctx);
}
bool InstallBhProtectBypass()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x328d3a4u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 4, true)) {
        CrashGuard::FullLog("BH-PROTECT bypass target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_bh_protect_init),
                       reinterpret_cast<void**>(&g_origBhInit));
    CrashGuard::FullLog("BH-PROTECT hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origBhInit));
    return st == RS_SUCCESS;
}

typedef jboolean (*NILibInitFn)(JNIEnv*, jclass, jobject, jstring, jstring, jint, jint, jint);
NILibInitFn g_origNILibInit = nullptr;
jboolean hook_NILib_init(JNIEnv* env, jclass cls, jobject ctx, jstring s1, jstring s2, jint a, jint b, jint c)
{
    CrashGuard::FullLog("JNILib.init ENTER env=%p ctx=%p", reinterpret_cast<void*>(env), reinterpret_cast<void*>(ctx));
    jboolean result = JNI_FALSE;
    if (g_origNILibInit) result = g_origNILibInit(env, cls, ctx, s1, s2, a, b, c);
    CrashGuard::FullLog("JNILib.init RETURN %d; protection init complete", (int)result);
    g_init_done = 1;
    return result;
}
bool InstallNILibInitLogHook()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x5a30894u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("JNILib.init hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_NILib_init),
                       reinterpret_cast<void**>(&g_origNILibInit));
    CrashGuard::FullLog("JNILib.init hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origNILibInit));
    return st == RS_SUCCESS;
}

typedef void (*RenderStateFn)(void*);
RenderStateFn g_origRenderStateFn = nullptr;
int g_renderStateHits = 0;
void hook_render_state_fn(void* self)
{
    int state = -1;
    uintptr_t base = CGameAPI::GetBase();
    if (base) {
        uintptr_t p = base + 0xaeb35a0u;
        if (CGameAPI::IsEngineRange(p, 4, false)) state = *reinterpret_cast<int*>(p);
    }
    int n = ++g_renderStateHits;
    if (n <= 80 || (n % 200) == 0) CrashGuard::FullLog("RENDER STATE fn #%d state=%d self=%p", n, state, self);
    if (g_origRenderStateFn) g_origRenderStateFn(self);
}
bool InstallRenderStateHook()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x43ff8c4u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("render-state hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_render_state_fn),
                       reinterpret_cast<void**>(&g_origRenderStateFn));
    CrashGuard::FullLog("render-state hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origRenderStateFn));
    return st == RS_SUCCESS;
}

typedef void (*FrameFn)();
FrameFn g_origFrameFn = nullptr;
int g_frameHits = 0;
void hook_frame_fn()
{
    int n = ++g_frameHits;
    if (n <= 5 || (n % 300) == 0) CrashGuard::FullLog("FRAME fn #%d", n);
    if (g_origFrameFn) g_origFrameFn();
}
bool InstallFrameHook()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0xf94048u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("frame hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_frame_fn),
                       reinterpret_cast<void**>(&g_origFrameFn));
    CrashGuard::FullLog("frame hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origFrameFn));
    return st == RS_SUCCESS;
}

typedef jint (*NativeRunMainFn)(JNIEnv*, jclass, jstring, jstring, jobject);
NativeRunMainFn g_origNativeRunMain = nullptr;
jint hook_nativeRunMain(JNIEnv* env, jclass cls, jstring lib, jstring func, jobject args)
{
    CrashGuard::FullLog("nativeRunMain ENTER lib=%p func=%p args=%p", reinterpret_cast<void*>(env),
                        reinterpret_cast<void*>(lib), reinterpret_cast<void*>(func));
    jint r = g_origNativeRunMain ? g_origNativeRunMain(env, cls, lib, func, args) : -1;
    CrashGuard::FullLog("nativeRunMain RETURN %d", (int)r);
    return r;
}
bool InstallNativeRunMainHook()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x6dc7e80u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("nativeRunMain hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_nativeRunMain),
                       reinterpret_cast<void**>(&g_origNativeRunMain));
    CrashGuard::FullLog("nativeRunMain hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origNativeRunMain));
    return st == RS_SUCCESS;
}

typedef int (*SDLMainFn)(int, char**);
SDLMainFn g_origSDLMain = nullptr;
int hook_sdl_main(int argc, char** argv)
{
    CrashGuard::FullLog("SDL_main ENTER argc=%d argv=%p", argc, reinterpret_cast<void*>(argv));
    int r = g_origSDLMain ? g_origSDLMain(argc, argv) : 0;
    CrashGuard::FullLog("SDL_main RETURN %d", r);
    return r;
}
bool InstallSDLMainHook()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x4294608u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("SDL_main hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_sdl_main),
                       reinterpret_cast<void**>(&g_origSDLMain));
    CrashGuard::FullLog("SDL_main hook target=%p status=%d orig=%p", reinterpret_cast<void*>(addr), st,
                        reinterpret_cast<void*>(g_origSDLMain));
    return st == RS_SUCCESS;
}

typedef int (*ImageVerifyFn)(void*, void*, void*, void*, void*, void*);
ImageVerifyFn g_origImageVerify = nullptr;
int hook_image_verify(void* a, void* b, void* c, void* d, void* e, void* f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    static unsigned s_calls = 0;
    if (++s_calls <= 3) CrashGuard::FullLog("image.verify BYPASSED #%u", s_calls);
    return 1;
}
bool InstallImageVerifyBypass()
{
    uintptr_t base = CGameAPI::GetBase();
    uintptr_t addr = base ? (base + 0x4895d54u) : 0;
    if (!addr || !CGameAPI::IsEngineRange(addr, 8, true)) {
        CrashGuard::FullLog("image.verify hook target invalid=%p", reinterpret_cast<void*>(addr));
        return false;
    }
    int st = DobbyHook(reinterpret_cast<void*>(addr), reinterpret_cast<void*>(&hook_image_verify),
                       reinterpret_cast<void**>(&g_origImageVerify));
    CrashGuard::FullLog("image.verify hook target=%p status=%d", reinterpret_cast<void*>(addr), st);
    return st == RS_SUCCESS;
}

bool PatchInstruction32(uintptr_t addr, uint32_t value)
{
    if (!addr || !CGameAPI::IsEngineRange(addr, 4, true)) return false;
    const long ps = sysconf(_SC_PAGESIZE);
    const uintptr_t page = addr & ~static_cast<uintptr_t>(ps - 1);
    if (mprotect(reinterpret_cast<void*>(page), static_cast<size_t>(ps), PROT_READ | PROT_WRITE) != 0) return false;
    const uint32_t before = *reinterpret_cast<volatile uint32_t*>(addr);
    *reinterpret_cast<volatile uint32_t*>(addr) = value;
    __builtin___clear_cache(reinterpret_cast<char*>(addr), reinterpret_cast<char*>(addr + 4));
    mprotect(reinterpret_cast<void*>(page), static_cast<size_t>(ps), PROT_READ | PROT_EXEC);
    const uint32_t after = *reinterpret_cast<volatile uint32_t*>(addr);
    CrashGuard::FullLog("PATCH32 %p: %08x -> %08x (want %08x) ok=%d",
                        reinterpret_cast<void*>(addr), before, after, value, after == value);
    return after == value;
}

bool InstallImageVerdictPatch()
{
    uintptr_t base = CGameAPI::GetBase();
    if (!base) return false;
    
    
    
    
    
    const uint32_t kBranchToSkip = 0x14000006u; 
    bool ok = PatchInstruction32(base + 0x6092200u, kBranchToSkip);
    CrashGuard::FullLog("bh-protect verdict branch patch=%d target=%p", ok ? 1 : 0,
                        reinterpret_cast<void*>(base + 0x6092200u));
    return ok;
}
}

extern "C"
jint JNI_OnLoad(JavaVM* vm, void* reserved)
{
    g_jvm = vm;
    JNIEnv* env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK)
        return JNI_ERR;

#if DIAG_MODE == 4
    InstallLogHooks();
    return JNI_VERSION_1_6;
#endif

#if DIAG_MODE == 3
    CrashGuard::FullLog("DIAG MODE 3: minimal JNI_OnLoad only");
    return JNI_VERSION_1_6;
#endif

    jclass transport = env->FindClass("com/blackhub/bronline/game/core/JNIJSONTransport");
    if (transport) {
        g_errorDialogMethod = env->GetStaticMethodID(transport, "showErrorDialog", "(Ljava/lang/String;)V");
        
        
        g_onJsonDataMethod = env->GetStaticMethodID(transport, "onJsonDataIncoming", "(I[B)V");
        if (g_errorDialogMethod || g_onJsonDataMethod) {
            g_jsonTransportClass = static_cast<jclass>(env->NewGlobalRef(transport));
        }
        env->DeleteLocalRef(transport);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();

    jclass jniLib = env->FindClass("com/blackhub/bronline/game/core/JNILib");
    if (jniLib) {
        g_deliverJsonMethod = env->GetStaticMethodID(jniLib, "deliverJson", "(ILorg/json/JSONObject;)V");
        if (g_deliverJsonMethod || true) g_jniLibClass = static_cast<jclass>(env->NewGlobalRef(jniLib));
        env->DeleteLocalRef(jniLib);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
    jclass jsonObj = env->FindClass("org/json/JSONObject");
    if (jsonObj) {
        g_jsonObjectCtor = env->GetMethodID(jsonObj, "<init>", "(Ljava/lang/String;)V");
        if (g_jsonObjectCtor) g_jsonObjectClass = static_cast<jclass>(env->NewGlobalRef(jsonObj));
        env->DeleteLocalRef(jsonObj);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
    CrashGuard::FullLog("JNILib bridge init deliver=%p jsonCtor=%p", reinterpret_cast<void*>(g_deliverJsonMethod), reinterpret_cast<void*>(g_jsonObjectCtor));

    CrashGuard::FullLog("=== JNI_OnLoad start: initializing offsets ===");
    CApp::Initialise(eAppInit::APP_INIT_OFFSETS);
    CrashGuard::FullLog("=== JNI_OnLoad offsets initialized ===");
#if DIAG_MODE == 0
    for (int i = 0; i < 300 && !DecryptedImageReady(); ++i) usleep(10000);
    {
        uintptr_t base = CGameAPI::GetBase();
        g_origNILibInit = base ? reinterpret_cast<NILibInitFn>(base + 0x5a30894u) : nullptr;
        if (g_jniLibClass && g_origNILibInit) {
            JNINativeMethod method {};
            method.name = const_cast<char*>("init");
            method.signature = const_cast<char*>("(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;III)Z");
            method.fnPtr = reinterpret_cast<void*>(&hook_NILib_init);
            jint st = env->RegisterNatives(g_jniLibClass, &method, 1);
            CrashGuard::FullLog("RegisterNatives init status=%d orig=%p", (int)st, reinterpret_cast<void*>(g_origNILibInit));
            if (env->ExceptionCheck()) env->ExceptionClear();
        } else {
            CrashGuard::FullLog("RegisterNatives init skipped: class=%p orig=%p", reinterpret_cast<void*>(g_jniLibClass), reinterpret_cast<void*>(g_origNILibInit));
        }
    }
#endif

    pthread_t ptid;
    if (pthread_create(&ptid, NULL, hack_thread, NULL) != 0) {
        return JNI_ERR;
    }
    pthread_detach(ptid);

    return JNI_VERSION_1_6;
}

extern RakClientInterface* pRakClient;

static bool DecryptedImageReady()
{
    const uintptr_t base = CGameAPI::GetBase();
    if (!base) return false;
    static const unsigned char kTextStart[] = {0x5f,0x24,0x03,0xd5,0xa0,0x5b,0x04,0xf0,0x00,0x00,0x06,0x91,0x6f,0x87,0xd6,0x15};
    static const unsigned char kProcess[] = {0xff,0x43,0x02,0xd1,0xfd,0x7b,0x05,0xa9,0xf7,0x33,0x00,0xf9,0xf6,0x57,0x07,0xa9};
    static const unsigned char kIsConn[] = {0xfd,0x7b,0xbf,0xa9,0xfd,0x03,0x00,0x91,0x9a,0xbc,0xff,0x97,0x1f,0x04,0x00,0x71};
    return std::memcmp(reinterpret_cast<const void*>(base + 0xaebe80u), kTextStart, sizeof(kTextStart)) == 0 &&
           std::memcmp(reinterpret_cast<const void*>(base + 0x2fb67c8u), kProcess, sizeof(kProcess)) == 0 &&
           std::memcmp(reinterpret_cast<const void*>(base + 0x7df36a0u), kIsConn, sizeof(kIsConn)) == 0;
}

namespace
{
typedef void (*ExitFn)(int);
typedef void (*AbortFn)(void);
ExitFn g_origExit = nullptr;
ExitFn g_orig_Exit = nullptr;
ExitFn g_orig_ExitUpper = nullptr;
AbortFn g_origAbort = nullptr;

void hook_Exit(int code)
{
    CrashGuard::FullLog("LIBC exit(%d) called", code);
    if (g_origExit) g_origExit(code);
}
void hook__Exit(int code)
{
    CrashGuard::FullLog("LIBC _exit(%d) called", code);
    if (g_orig_Exit) g_orig_Exit(code);
}
void hook_ExitUpper(int code)
{
    CrashGuard::FullLog("LIBC _Exit(%d) called", code);
    if (g_orig_ExitUpper) g_orig_ExitUpper(code);
}
void hook_Abort()
{
    CrashGuard::FullLog("LIBC abort() called");
    if (g_origAbort) g_origAbort();
}

void HookLibcExit(const char* name, void* replacement, void** original)
{
    void* addr = dlsym(RTLD_DEFAULT, name);
    if (!addr) {
        CrashGuard::FullLog("LIBC %s not found", name);
        return;
    }
    void* orig = nullptr;
    int st = DobbyHook(addr, replacement, &orig);
    *original = orig;
    CrashGuard::FullLog("LIBC hook %s addr=%p status=%d orig=%p", name, addr, st, orig);
    if (st != RS_SUCCESS) *original = nullptr;
}

void* watchdog_thread(void*)
{
    for (unsigned tick = 1; tick <= 180; ++tick) {
        usleep(200000);
        CrashGuard::KeepAlive();
        if ((tick % 5) == 0) CrashGuard::FullLog("WATCHDOG alive tick=%u", tick);
    }
    return nullptr;
}
}

void* hack_thread(void* args)
{
	while(!DecryptedImageReady()) {
        usleep(10000);
    }

    CrashGuard::FullLog("Game library decrypted, base=%p", reinterpret_cast<void*>(CGameAPI::GetBase()));
    if (!CGameAPI::ValidateEngineBuild()) {
        StartupError("ONLINE RUSSIA: incompatible game library. Use the tested Black Russia APK.");
        return nullptr;
    }

    for (int i = 0; i < 3000 && !g_init_done; ++i) usleep(10000);
    CrashGuard::FullLog("hack_thread: init_done wait finished=%d", g_init_done);
    CrashGuard::Install();
    CrashGuard::FullLog("CrashGuard installed");
    CrashGuard::FullLog("PLUGIN BUILD TURNLIGHTS-FIX-5109 2026-12-21");
#if CAPTURE_LOGS
    InstallLogHooks();
#endif
#if DIAG_MODE == 1
    CrashGuard::FullLog("DIAG MODE 1: skip ApiPatch/RegisterRPCs/game hooks/libc hooks");
    {
        pthread_t wtid;
        if (pthread_create(&wtid, NULL, watchdog_thread, NULL) == 0) pthread_detach(wtid);
    }
    CrashGuard::FullLog("WATCHDOG started");
    pthread_exit(nullptr);
    return nullptr;
#endif
    CrashGuard::FullLog("ApiPatch.Apply -> %d", ApiPatch::Apply());
    RegisterRPCs(pRakClient);
    CrashGuard::FullLog("RegisterRPCs done; pRakClient=%p", reinterpret_cast<void*>(pRakClient));
    CrashGuard::FullLog("Skip HideDebugCoords (offset not verified)");
    
    
    
    for (int i = 0; i < 3000 && !g_game_systems_ready; ++i) usleep(10000);
    CrashGuard::FullLog("game_systems_ready=%d; installing game code hooks", g_game_systems_ready);

    static void* thunkOriginals[4] = {};
    void* targets[] = {
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClient::Connect"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClient::Send"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClient::RPC"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("CGame::Process"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClientInterface::Connect"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClientInterface::Send"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClientInterface::RPC"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClient::IsConnected"))),
        reinterpret_cast<void*>(CGameAPI::GetBase(xorstr("RakClientInterface::IsConnected")))
    };
    void* replacements[] = {
        reinterpret_cast<void*>(&hook_RakClient__Connect),
        reinterpret_cast<void*>(&hook_RakClient__Send),
        reinterpret_cast<void*>(&hook_RakClient__RPC),
        reinterpret_cast<void*>(&hook_CGame_Process),
        reinterpret_cast<void*>(&hook_RakClient__Connect),
        reinterpret_cast<void*>(&hook_RakClient__Send),
        reinterpret_cast<void*>(&hook_RakClient__RPC),
        reinterpret_cast<void*>(&hook_RakClient__IsConnected),
        reinterpret_cast<void*>(&hook_RakClient__IsConnected)
    };
    void** originals[] = {
        reinterpret_cast<void**>(&orig_RakClient__Connect),
        reinterpret_cast<void**>(&orig_RakClient__Send),
        reinterpret_cast<void**>(&orig_RakClient__RPC),
        reinterpret_cast<void**>(&orig_CGame__Process),
        &thunkOriginals[0],
        &thunkOriginals[1],
        &thunkOriginals[2],
        reinterpret_cast<void**>(&orig_RakClient__IsConnected),
        &thunkOriginals[3]
    };
    
    const size_t kRequiredHooks = 9;
    for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); ++i) {
        const uintptr_t address = reinterpret_cast<uintptr_t>(targets[i]);
        CrashGuard::FullLog("HOOK target[%zu]=%p range_ok=%d", i, reinterpret_cast<void*>(address), address ? (int)CGameAPI::IsEngineRange(address, 4, true) : 0);
        if (!address && i >= kRequiredHooks) continue;
        if (!address || !CGameAPI::IsEngineRange(address, 4, true)) {
            StartupError("ONLINE RUSSIA: hook target is outside game executable memory.");
            return nullptr;
        }
    }
    for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); ++i) {
        if (!targets[i] && i >= kRequiredHooks) continue;
#if DIAG_MODE == 2
        if (i == 3) { CrashGuard::FullLog("DIAG MODE 2: skip CGame::Process hook"); continue; }
#endif
        const int status = DobbyHook(targets[i], replacements[i], originals[i]);
        CrashGuard::FullLog("HOOK DobbyHook[%zu] target=%p status=%d orig=%p", i, targets[i], status, originals[i] ? *originals[i] : nullptr);
        if (status != RS_SUCCESS || !*originals[i]) {
            StartupError("ONLINE RUSSIA: network hooks failed. Restart with the tested APK.");
            return nullptr;
        }
    }

    {   
        const uintptr_t chatFn = CGameAPI::GetBase(xorstr("CChat::AddDebugMessage"));
        CrashGuard::FullLog("CChat::AddDebugMessage=%p range_ok=%d", reinterpret_cast<void*>(chatFn), chatFn ? (int)CGameAPI::IsEngineRange(chatFn, 4, true) : 0);
        if (chatFn && CGameAPI::IsEngineRange(chatFn, 4, true)) {
            if (DobbyHook(reinterpret_cast<void*>(chatFn), reinterpret_cast<void*>(&hook_CChat__AddDebugMessage),
                          reinterpret_cast<void**>(&orig_CChat__AddDebugMessage)) != RS_SUCCESS)
                orig_CChat__AddDebugMessage = nullptr;
        }
    }
    {
        const uintptr_t kbFn = CGameAPI::GetBase(xorstr("Java_com_blackhub_bronline_game_core_keyboardHelper_SoftwareKeyboardBridge_nativeOnSetVisible"));
        if (kbFn && CGameAPI::IsEngineRange(kbFn, 4, true)) {
            const int kbStatus = DobbyHook(reinterpret_cast<void*>(kbFn),
                reinterpret_cast<void*>(&hook_KeyboardVisibility),
                reinterpret_cast<void**>(&orig_KeyboardVisibility));
            CrashGuard::FullLog("KEYBOARD hook=%p status=%d", (void*)kbFn, kbStatus);
        } else {
            CrashGuard::FullLog("KEYBOARD hook target invalid=%p", (void*)kbFn);
        }
    }
    CrashGuard::FullLog("Skip optional HudButtons/GuiEventLogger hooks until offset verification");
    CrashGuard::FullLog("Skip watchdog/libc exit hooks for test");
    g_hooks_ready = 1;

	pthread_exit(nullptr);
    return nullptr;
}

