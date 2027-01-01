// by reqtv & larevisegod
#pragma once
#include <cstdint>
#include <sys/types.h> 





namespace CrashGuard
{
    enum Feature : int { FEAT_HUD = 0, FEAT_NITRO, FEAT_RELOAD, FEAT_RPC, FEAT_SEND, FEAT_TICK, FEAT_COUNT };

    void Install();            
    void KeepAlive();          
    void Tick();               
    bool RunGuarded(void (*fn)(void*), void* arg);

    
    bool FeatureEnabled(Feature f);
    void ReportFault(Feature f);
    
    bool RunFeature(Feature f, void (*fn)(void*), void* arg);

    uint32_t TotalFaults();

    
    void BRLog(int prio, const char* tag, const char* fmt, ...) __attribute__((format(printf, 3, 4)));
    void FullLog(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

    
    
    void AppendToCache(const char* name, const char* text, size_t len, off_t truncOver = 0);
}
