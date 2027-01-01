// by reqtv & larevisegod
#include "game/crash_guard.h"

#include "netrpc.h"
#include "xorstr.h"

#include "plugin.h"
#include "common.h"
#include "../client_config.h"
#include "netgame.h"
#include "game/chat.h"
#include "text_encoding.h"
#include "textdraw_protocol.h"
#include "vehicle_spawn.h"
#include "vendor/nlohmann/json.hpp"
#include "vendor/RakNet/StringCompressor.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>
#include <android/log.h>

extern RakClientInterface* pRakClient;

namespace
{
    void OrBlockedRpc(RPCParameters* p)
    {
        static unsigned int logged = 0;
        if (logged < 64u) {
            ++logged;
        }
    }

#if !defined(__aarch64__)
    
    struct GameRpcPair { uintptr_t arm64; uintptr_t arm32; };
    const GameRpcPair kGameRpc32[] = {
        {0xB1A500, 0xDE16FD}, 
        {0x174388C, 0xDE1C59}, 
        {0x174396C, 0xDE1D8D}, 
        {0x1743B08, 0xDE1E1D}, 
        {0x1743CD0, 0xDE1F5D}, 
        {0x1743CD0, 0xDE1F81}, 
        {0x1743DFC, 0xDE22F1}, 
        {0x1744354, 0xDE2551}, 
        {0x174565C, 0xDE3B71}, 
        {0x1746568, 0xDE47C1}, 
        {0x13ADCD4, 0xDE4849}, 
        {0xB03660, 0xDE4905}, 
        {0x17468B8, 0xDE499D}, 
        {0x17468B8, 0xDE4A25}, 
        {0x1746B04, 0xDE4BAD}, 
        {0x1746C58, 0xDE4C35}, 
        {0x1746C58, 0xDE4CC1}, 
        {0x1746E74, 0xDE4E3D}, 
        {0x1746E74, 0xDE4EB1}, 
        {0x1747218, 0xDE4FFD}, 
        {0x1747358, 0xDE50E1}, 
        {0x17473F0, 0xDE5151}, 
        {0x17478A0, 0xDE5521}, 
        {0x1747B1C, 0xDE57E5}, 
        {0x1747CB4, 0xDE5861}, 
        {0x1747D88, 0xDE5921}, 
        {0x1747E34, 0xDE5A49}, 
        {0x1748094, 0xDE5B4D}, 
        {0x1748188, 0xDE5BED}, 
        {0x1748188, 0xDE5C7D}, 
        {0x174832C, 0xDE5D51}, 
        {0x1748A48, 0xDE63CD}, 
        {0x1748A48, 0xDE63F9}, 
        {0x1748A48, 0xDE6489}, 
        {0x17488B8, 0xDE64FD}, 
        {0x1748DEC, 0xDE6571}, 
        {0x1748DEC, 0xDE65FD}, 
        {0x17488B8, 0xDE6675}, 
        {0x17488B8, 0xDE6689}, 
        {0x1749024, 0xDE6721}, 
        {0x1749024, 0xDE678D}, 
        {0x17491BC, 0xDE6821}, 
        {0x1749300, 0xDE68E5}, 
        {0x1749444, 0xDE698D}, 
        {0x1749444, 0xDE6A2D}, 
        {0x1749600, 0xDE6AD5}, 
        {0x17496A0, 0xDE6C91}, 
        {0x17496A0, 0xDE6D09}, 
        {0x1749A1C, 0xDE6D7D}, 
        {0x1749A1C, 0xDE6E0D}, 
        {0x1749C54, 0xDE6EE5}, 
        {0x1749A30, 0xDE6FF9}, 
        {0x1749A30, 0xDE7069}, 
        {0x1749F14, 0xDE7101}, 
        {0x174A06C, 0xDE7191}, 
        {0x174A16C, 0xDE7295}, 
        {0xBB3250, 0xDE73BD}, 
        {0xB755B4, 0xDE7469}, 
        {0x174A4F0, 0xDE757D}, 
        {0x174A4F0, 0xDE765D}, 
        {0x174A4F0, 0xDE7701}, 
        {0x174A4F0, 0xDE77E5}, 
        {0x174A4F0, 0xDE7891}, 
        {0x174BC24, 0xDE8A61}, 
        {0x174BC24, 0xDE8C71}, 
        {0x174BC24, 0xDE8D49}, 
        {0x174BC24, 0xDE8DD1}, 
        {0x163CE90, 0xDE985D}, 
        {0x163CF64, 0xDE98DD}, 
        {0x163D074, 0xDE998D}, 
        {0x163D184, 0xDE9A3D}, 
        {0x163D28C, 0xDE9AE9}, 
        {0x174D904, 0xDE9FA5}, 
        {0x174E28C, 0xDEA6ED}, 
        {0x174E454, 0xDEA7D1}, 
        {0x174E608, 0xDEA981}, 
        {0xBD9C70, 0xDEAF01}, 
        {0x163F41C, 0xDEB36D}, 
        {0x163F564, 0xDEB455}, 
        {0x163FA84, 0xDEB831}, 
        {0x163FBA4, 0xDEB8FD}, 
        {0x163FD60, 0xDEBA31}, 
        {0x163FDD4, 0xDEBA81}, 
        {0x1640004, 0xDEBBF1}, 
        {0x1640078, 0xDEBC41}, 
        {0x164026C, 0xDEBD81}, 
        {0x1640364, 0xDEBE31}, 
        {0x1641204, 0xDECC21}, 
        {0x1641354, 0xDECD0D}, 
        {0x1641D58, 0xDED459}, 
        {0x16423A8, 0xDED961}, 
        {0x17568C8, 0xDF1411}, 
        {0x1756B78, 0xDF1671}, 
        {0x1756EC0, 0xDF17E1}, 
        {0x1756EC0, 0xDF18B1}, 
        {0x1756FF0, 0xDF192D}, 
        {0x1756FF0, 0xDF19B9}, 
        {0x1756FF0, 0xDF1A35}, 
        {0x17573E0, 0xDF1B71}, 
        {0x1757430, 0xDF1C41}, 
        {0x1757654, 0xDF1CD9}, 
        {0x1757654, 0xDF1D61}, 
        {0x1757654, 0xDF1E05}, 
    };
#endif

    uintptr_t OrGameRpc(uintptr_t offset)
    {
#if !defined(__aarch64__)
        uintptr_t mapped = 0;
        for (const GameRpcPair& pair : kGameRpc32) {
            if (pair.arm64 == offset) { mapped = pair.arm32; break; }
        }
        offset = mapped;
#endif
        return offset ? CGameAPI::m_address + offset : reinterpret_cast<uintptr_t>(&OrBlockedRpc);
    }

    bool RecodeText8(RakNet::BitStream& in, RakNet::BitStream& out)
    {
        uint8_t length = 0;
        char buffer[256];
        if (!in.Read(length) || !in.Read(buffer, length)) {
            return false;
        }
        const std::string utf = TextEncoding::ToUtf8(buffer, length);
        const size_t utfLength = TextEncoding::Utf8PrefixBytes(utf, 255);
        out.Write(static_cast<uint8_t>(utfLength));
        out.Write(utf.data(), static_cast<int>(utfLength));
        return true;
    }

    bool RecodeCompressedText(RakNet::BitStream& in, RakNet::BitStream& out, int maxChars)
    {
        char text[8193];
        if (maxChars > 8192) maxChars = 8192;
        text[0] = '\0';
        if (!StringCompressor::Instance()->DecodeString(text, maxChars, &in)) {
            return false;
        }
        const std::string utf = TextEncoding::ToUtf8(text, std::strlen(text));
        const size_t utfLength = TextEncoding::Utf8PrefixBytes(utf, 16384u);
        out.Write(static_cast<uint32_t>(utfLength));
        out.Write(utf.data(), static_cast<int>(utfLength));
        return true;
    }

    void CallWithPayload(RPCParameters* p, RakNet::BitStream& out, uintptr_t offset)
    {
        RPCParameters converted = *p;
        converted.input = out.GetData();
        converted.numberOfBitsOfData = out.GetNumberOfBitsUsed();
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(offset))(&converted);
    }

    bool DecodeDialogCompressed(RakNet::BitStream& in, char* buf, int maxChars)
    {
        buf[0] = '\0';
        return StringCompressor::Instance()->DecodeString(buf, maxChars, &in);
    }

    void EmitDialog(RPCParameters* p, uint16_t dialogId, uint8_t style,
                    const std::string& title, const std::string& button1,
                    const std::string& button2, const std::string& text,
                    uintptr_t offset, const char* method)
    {
        RakNet::BitStream out;
        out.Write(dialogId);
        out.Write(style);
        const std::string* parts[3] = { &title, &button1, &button2 };
        for (int i = 0; i < 3; ++i) {
            const size_t len = TextEncoding::Utf8PrefixBytes(*parts[i], 255);
            out.Write(static_cast<uint8_t>(len));
            out.Write(parts[i]->data(), static_cast<int>(len));
        }
        const size_t textLen = TextEncoding::Utf8PrefixBytes(text, 16384u);
        out.Write(static_cast<uint32_t>(textLen));
        out.Write(text.data(), static_cast<int>(textLen));
        CrashGuard::FullLog("DIALOG -> java (%s) id=%u style=%u title=%u b1=%u b2=%u text=%u outBits=%u",
            method, (unsigned)dialogId, (unsigned)style, (unsigned)title.size(),
            (unsigned)button1.size(), (unsigned)button2.size(), (unsigned)text.size(),
            (unsigned)out.GetNumberOfBitsUsed());
        nlohmann::json j;
        j["o"] = 1;
        j["i"] = (unsigned)style;
        j["c"] = title;
        j["s"] = text;
        j["l"] = button1;
        j["r"] = button2;
        const std::string json = j.dump();
        CrashGuard::FullLog("DIALOG json len=%u head=%.240s", (unsigned)json.size(), json.c_str());
        CNetGame::DeliverJavaGuiJson(10, json.c_str());
    }

    void DialogToNewClient(RPCParameters* p, uintptr_t offset)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 40u) {
            CrashGuard::FullLog("DIALOG reject: bad params bits=%u", p ? p->numberOfBitsOfData : 0u);
            return;
        }
        const unsigned bytes = (p->numberOfBitsOfData + 7u) / 8u;
        char hex[64] = {};
        for (unsigned i = 0; i < bytes && i < 16; ++i) snprintf(hex + i * 3, 4, "%02X ", p->input[i]);
        CrashGuard::FullLog("DIALOG raw bits=%u bytes=%u head=%s", p->numberOfBitsOfData, bytes, hex);
        RakNet::BitStream in(p->input, bytes, false);
        uint16_t dialogId = 0;
        uint8_t style = 0;
        if (!in.Read(dialogId) || !in.Read(style)) {
            CrashGuard::FullLog("DIALOG reject: header read failed");
            return;
        }
        const int afterHeader = in.GetReadOffset();

        
        {
            bool ok = true;
            std::string parts[3];
            for (int i = 0; i < 3; ++i) {
                uint8_t sl = 0;
                if (!in.Read(sl) || (uint32_t)in.GetNumberOfUnreadBits() < (uint32_t)sl * 8u) { ok = false; break; }
                char buf[256] = {};
                if (sl && !in.Read(buf, sl)) { ok = false; break; }
                parts[i] = TextEncoding::ToUtf8(buf, sl);
            }
            if (ok) {
                std::string text;
                bool textOk = false;
                if (in.GetNumberOfUnreadBits() >= 32) {
                    const int saved = in.GetReadOffset();
                    uint32_t rawLen = 0;
                    if (in.Read(rawLen) && rawLen <= 8192u && rawLen * 8u <= (uint32_t)in.GetNumberOfUnreadBits()) {
                        std::vector<char> raw(rawLen + 1, 0);
                        if (in.Read(raw.data(), (int)rawLen)) {
                            text = TextEncoding::ToUtf8(raw.data(), rawLen);
                            textOk = true;
                        }
                    }
                    if (!textOk) in.SetReadOffset(saved);
                }
                if (!textOk) {
                    char cbuf[8193] = {};
                    if (DecodeDialogCompressed(in, cbuf, 8192)) {
                        text = TextEncoding::ToUtf8(cbuf, std::strlen(cbuf));
                        textOk = true;
                    }
                }
                if (textOk) {
                    EmitDialog(p, dialogId, style, parts[0], parts[1], parts[2], text, offset, "A");
                    return;
                }
            }
            CrashGuard::FullLog("DIALOG format A failed, trying compressed strings");
        }

        
        in.SetReadOffset(afterHeader);
        {
            char t[256] = {}, b1[256] = {}, b2[256] = {}, tx[8193] = {};
            if (DecodeDialogCompressed(in, t, 255) && DecodeDialogCompressed(in, b1, 255) &&
                DecodeDialogCompressed(in, b2, 255) && DecodeDialogCompressed(in, tx, 8192)) {
                EmitDialog(p, dialogId, style,
                    TextEncoding::ToUtf8(t, std::strlen(t)),
                    TextEncoding::ToUtf8(b1, std::strlen(b1)),
                    TextEncoding::ToUtf8(b2, std::strlen(b2)),
                    TextEncoding::ToUtf8(tx, std::strlen(tx)), offset, "B");
                return;
            }
            CrashGuard::FullLog("DIALOG reject: both formats failed (unread=%d)", in.GetNumberOfUnreadBits());
        }
    }

    struct PendingChatMsg { uint32_t color; std::string text; };
    std::vector<PendingChatMsg> g_pendingChat;

    void OrQueueIncomingChat(uint32_t color, const std::string& text) {
        if (g_pendingChat.size() >= 64) g_pendingChat.erase(g_pendingChat.begin());
        g_pendingChat.push_back({color, text});
    }


    void ClientMessageNew(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 64u) {
            return;
        }
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        uint32_t color = 0, length = 0;
        char text[4097];
        if (!in.Read(color) || !in.Read(length) || length > 4096u || !in.Read(text, static_cast<int>(length))) {
            return;
        }
        const std::string utf = TextEncoding::ToUtf8(text, length);
        static unsigned s_chatLog = 0;
        if (s_chatLog < 8) {
            ++s_chatLog;
            CrashGuard::FullLog("CHAT IN color=%08X len=%u text=%.120s", (unsigned)color, (unsigned)utf.size(), utf.c_str());
        }
        
        
        OrQueueIncomingChat(color, utf);
    }

    void ChatBubbleNew(RPCParameters* p)
    {
        constexpr unsigned int kFixedBytes = 14u;
        if (!p || !p->input || p->numberOfBitsOfData < (kFixedBytes + 1u) * 8u) {
            return;
        }
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        RakNet::BitStream out;
        out.Write(reinterpret_cast<const char*>(p->input), kFixedBytes);
        in.SetReadOffset(kFixedBytes * 8u);
        if (!RecodeText8(in, out)) {
            return;
        }
        CallWithPayload(p, out, 0x3126800);
    }

    void GameTextNew(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 96u) {
            return;
        }
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        int32_t style = 0, time = 0;
        uint32_t length = 0;
        char text[1025];
        if (!in.Read(style) || !in.Read(time) || !in.Read(length) || length > 1024u ||
            !in.Read(text, static_cast<int>(length))) {
            return;
        }
        const std::string utf = TextEncoding::ToUtf8(text, length);
        RakNet::BitStream out;
        out.Write(style);
        out.Write(time);
        out.Write(static_cast<uint32_t>(utf.size()));
        out.Write(utf.data(), static_cast<int>(utf.size()));
        CallWithPayload(p, out, 0x30E7780);
    }

    uint64_t g_forceControlsAtMs = 0;
    int g_forceControlsTries = 0;

    void RequestSpawnNew(RPCParameters* p) {
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E0A04))(p);
        const unsigned bits = p ? p->numberOfBitsOfData : 0u;
        timespec ts {}; clock_gettime(CLOCK_MONOTONIC, &ts); g_forceControlsAtMs = uint64_t(ts.tv_sec) * 1000ULL + uint64_t(ts.tv_nsec) / 1000000ULL + 350;
        if (g_forceControlsTries == 0) CrashGuard::FullLog("RPC_RequestSpawn handled bits=%u; scheduling controllable(1)", bits);
    }

    void PickupNew(RPCParameters* p) {
        if (p && p->input && p->numberOfBitsOfData >= 192u) {
            uint32_t pickupId = 0; float px = 0, py = 0, pz = 0;
            std::memcpy(&pickupId, p->input, 4);
            std::memcpy(&px, p->input + 12, 4);
            std::memcpy(&py, p->input + 16, 4);
            std::memcpy(&pz, p->input + 20, 4);
            CNetGame::RegisterPickupRpc(pickupId, px, py, pz);
        }
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E3DB8))(p);
    }

    void DestroyPickupNew(RPCParameters* p) {
        if (p && p->input && p->numberOfBitsOfData >= 32u) {
            uint32_t pickupId = 0;
            std::memcpy(&pickupId, p->input, 4);
            CNetGame::UnregisterPickupRpc(pickupId);
        }
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E3FBC))(p);
    }

    void ShowDialogNew(RPCParameters* p) {
        CrashGuard::FullLog("DIALOG SAMP received bits=%u", p ? p->numberOfBitsOfData : 0u);
        DialogToNewClient(p, 0x3126B80);
    }
    void ShowDialogExNew(RPCParameters* p) {
        CrashGuard::FullLog("DIALOG EX received bits=%u", p ? p->numberOfBitsOfData : 0u);
        DialogToNewClient(p, 0x3126B80);
    }

    void Create3DTextLabelNew(RPCParameters* p)
    {
        constexpr unsigned int kFixedBytes = 27u;
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        RakNet::BitStream out;
        out.Write(reinterpret_cast<const char*>(p->input), kFixedBytes);
        in.SetReadOffset(kFixedBytes * 8u);
        if (!RecodeCompressedText(in, out, 1024)) {
            return;
        }
        CallWithPayload(p, out, 0x30E4084);
    }
}

namespace
{
    uint16_t ReadLE16(const unsigned char* data)
    {
        return static_cast<uint16_t>(data[0]) |
            static_cast<uint16_t>(static_cast<uint16_t>(data[1]) << 8u);
    }

    void SafeCreate3DTextLabel(RPCParameters* p)
    {
        constexpr unsigned int kFixedBits = 216u;
        constexpr unsigned int kMaxPacketBytes = 8192u;
        constexpr uint16_t kMaxLabelId = 3551u;
        constexpr uint16_t kMaxPlayerId = 1503u;
        constexpr uint16_t kMaxVehicleId = 1999u;
        constexpr uint16_t kInvalidId = 0xFFFFu;

        const unsigned int bits = p ? p->numberOfBitsOfData : 0u;
        const uint64_t bytes64 = (static_cast<uint64_t>(bits) + 7u) / 8u;
        if (!p || !p->input || bits <= kFixedBits || bytes64 > kMaxPacketBytes) {
            return;
        }
        const unsigned int bytes = static_cast<unsigned int>(bytes64);

        const uint16_t labelId = ReadLE16(p->input);
        const uint8_t useLOS = p->input[22];
        const uint16_t attachedPlayer = ReadLE16(p->input + 23);
        const uint16_t attachedVehicle = ReadLE16(p->input + 25);
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float drawDistance = 0.0f;
        std::memcpy(&x, p->input + 6, sizeof(x));
        std::memcpy(&y, p->input + 10, sizeof(y));
        std::memcpy(&z, p->input + 14, sizeof(z));
        std::memcpy(&drawDistance, p->input + 18, sizeof(drawDistance));

        const bool validPlayer = attachedPlayer == kInvalidId || attachedPlayer <= kMaxPlayerId;
        const bool validVehicle = attachedVehicle == kInvalidId || attachedVehicle <= kMaxVehicleId;
        if (labelId > kMaxLabelId || useLOS > 1u || !validPlayer || !validVehicle ||
            !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
            !std::isfinite(drawDistance)) {
            return;
        }

        RakNet::BitStream check(p->input, bytes, false);
        check.SetWriteOffset(bits);
        check.SetReadOffset(kFixedBits);
        uint16_t encodedTextBits = 0;
        if (!check.ReadCompressed(encodedTextBits) ||
            check.GetNumberOfUnreadBits() < static_cast<int>(encodedTextBits)) {
            return;
        }

        Create3DTextLabelNew(p);
    }

    
    
    
    
    void SafeWorldVehicleRemove(RPCParameters* p)
    {
        const unsigned int bits = p ? p->numberOfBitsOfData : 0;
        const unsigned int bytes = (bits + 7u) / 8u;
        if (!p || !p->input || bytes < 2u || bytes > 64u) {
            return;
        }
        const uint16_t vehicleId = static_cast<uint16_t>(p->input[0]) |
            static_cast<uint16_t>(static_cast<uint16_t>(p->input[1]) << 8u);
        if (vehicleId == 0 || vehicleId >= 2000u) {
            return;
        }
        struct Ctx { RPCParameters params; unsigned char buf[72]; } ctx;
        std::memset(ctx.buf, 0, sizeof(ctx.buf));
        std::memcpy(ctx.buf, p->input, bytes);
        ctx.params = *p;
        ctx.params.input = ctx.buf;
        ctx.params.numberOfBitsOfData = bits;
        const uintptr_t handler = OrGameRpc(0x30E3384);
        if (!handler || handler == reinterpret_cast<uintptr_t>(&OrBlockedRpc)) {
            return;
        }
        struct Run { static void Do(void* a) {
            Ctx* c = static_cast<Ctx*>(a);
            reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E3384))(&c->params);
        } };
        if (!CrashGuard::RunGuarded(&Run::Do, &ctx)) {
            CrashGuard::BRLog(ANDROID_LOG_ERROR, "BRPlugin", "WorldVehicleRemove(%u): сбой подавлен", (unsigned)vehicleId);
        }
    }

    
    
    
    
    const uint8_t kProbeIds[] = { 1, 3, 4, 8, 11, 22, 23, 25, 26, 30 };
    struct ProbeState { bool active = false; int idx = -1; int64_t nextMs = 0; RPCParameters params; } g_probe;

    int64_t ProbeNowMs() { timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return int64_t(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000; }

    void SendInteractionList(const RPCParameters& tmpl, int id, bool show)
    {
        uint8_t buf[3] = { 2, 1, static_cast<uint8_t>(show ? (id & 0x7F) : -(id & 0x7F)) };
        RPCParameters q = tmpl;
        q.input = buf;
        q.numberOfBitsOfData = 24u;
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x312A684))(&q);
    }

    
    
    
    
    void CommonStuffLogged(RPCParameters* p)
    {
        auto native = reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x312A684));
        if (p && p->input && p->numberOfBitsOfData != 16u) {
            static unsigned s_csLog = 0;
            if (s_csLog < 20) {
                ++s_csLog;
                CrashGuard::FullLog("RPC168 raw bits=%u bytes=%02X %02X %02X %02X", (unsigned)p->numberOfBitsOfData,
                    p->input[0], p->numberOfBitsOfData > 8 ? p->input[1] : 0,
                    p->numberOfBitsOfData > 16 ? p->input[2] : 0, p->numberOfBitsOfData > 24 ? p->input[3] : 0);
            }
        }
        if (p && p->input && p->numberOfBitsOfData == 32u && p->input[0] == 6) {
            
            
            
            uint8_t buf[5] = { 6, p->input[1], p->input[2], p->input[3], 0 };
            RPCParameters q = *p;
            q.input = buf;
            q.numberOfBitsOfData = 40u;
            native(&q);
            return;
        }
        if (p && p->input && p->numberOfBitsOfData == 16u && p->input[0] == 2) {
            const unsigned toggle = p->input[1];
            static unsigned int s_logged = 0;
            if (s_logged < 100u) {
                ++s_logged;
                CrashGuard::BRLog(ANDROID_LOG_INFO, "BRPlugin", "HUD: RPC168 окно взаимодействия toggle=%u%s", toggle,
                                  ClientConfig::InteractionConvertShortForm ? " -> список кнопок" : "");
            }
            if (ClientConfig::InteractionConvertShortForm) {
                if (ClientConfig::InteractionProbe) {
                    if (toggle) {
                        g_probe.params = *p;
                        g_probe.active = true;
                        g_probe.idx = -1;
                        g_probe.nextMs = 0;
                    } else if (g_probe.active) {
                        if (g_probe.idx >= 0) SendInteractionList(g_probe.params, kProbeIds[g_probe.idx], false);
                        g_probe.active = false;
                    }
                    return;
                }
                const int id = static_cast<int>(ClientConfig::InteractionButtonId) & 0x7F;
                uint8_t buf[3] = { 2, 1, static_cast<uint8_t>(toggle ? id : -id) };
                RPCParameters q = *p;
                q.input = buf;
                q.numberOfBitsOfData = 24u;
                native(&q);
                return;
            }
        }
        native(p);
    }

    void SafeWorldPlayerRemove(RPCParameters* p)
    {
        const unsigned int bits = p ? p->numberOfBitsOfData : 0;
        const unsigned int bytes = (bits + 7u) / 8u;
        if (!p || !p->input || bytes < 2u) {
            return;
        }

        const uint16_t playerId = static_cast<uint16_t>(p->input[0]) |
            static_cast<uint16_t>(static_cast<uint16_t>(p->input[1]) << 8u);
        if (playerId >= 1504u) {
            return;
        }

        CPlayerPool* pool = CNetGame::GetPlayerPool();
        CRemotePlayer* remotePlayer = pool ? pool->GetAt(playerId) : nullptr;
        if (pool && !remotePlayer) {
            return;
        }
        if (remotePlayer && !remotePlayer->m_pPlayerPed) {
            return;
        }

        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E0DC4))(p);
    }
}

namespace
{
    void TraceAndCall(const char* name, uintptr_t offset, RPCParameters* params)
    {
        (void)name;
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(offset))(params);
    }

    void InitGameNew(RPCParameters* p)
    {
        using Handler = void(*)(RPCParameters*);
        const Handler handler = reinterpret_cast<Handler>(OrGameRpc(0x308B564u));
        if (!p || !handler) {
            return;
        }

        CrashGuard::BRLog(ANDROID_LOG_INFO, "BRTextDraw", "InitGame RPC received");
        FixBrokenRPC(RPC_InitGame, p, handler);
    }

    void TraceAddGangZone(RPCParameters* p)    { TraceAndCall("AddGangZone", 0x312F3DC, p); }
    void TraceFlashGangZone(RPCParameters* p)  { TraceAndCall("FlashGangZone", 0x312F5E4, p); }
    void TraceWorldVehicleAdd(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 224u) {
            CrashGuard::FullLog("VEH ADD reject bits=%u", p ? p->numberOfBitsOfData : 0u);
            return;
        }
        RakNet::BitStream bs(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        uint16_t vehicleId = 0;
        int32_t model = 0;
        float px = 0, py = 0, pz = 0, rot = 0, health = 0;
        uint16_t color = 0;
        if (!bs.Read(vehicleId) || !bs.Read(model) ||
            !bs.Read(px) || !bs.Read(py) || !bs.Read(pz) ||
            !bs.Read(rot) || !bs.Read(color) || !bs.Read(health) ||
            vehicleId == 0 || vehicleId >= 2000 || model < 400 || model > 50000 ||
            !std::isfinite(px) || !std::isfinite(py) || !std::isfinite(pz) ||
            !std::isfinite(rot) || !std::isfinite(health) || health < 0.0f || health > 100000.0f) {
            CrashGuard::FullLog("VEH ADD reject fields bits=%u id=%u model=%d", p->numberOfBitsOfData, (unsigned)vehicleId, (int)model);
            return;
        }
        BRNewVehiclePacked v {};
        v.VehicleID = vehicleId;
        v.iVehicleType = model;
        v.vecPos = { px, py, pz };
        v.fRotation = rot;
        v.aColor1 = static_cast<uint8_t>(color & 0xFF);
        v.aColor2 = static_cast<uint8_t>((color >> 8) & 0xFF);
        v.fHealth = health;
        v.cColor1 = -1;
        v.cColor2 = -1;
        if (bs.GetNumberOfUnreadBits() >= 96) {
            bs.Read(v.byteInterior);
            bs.Read(v.dwDoorDamageStatus);
            bs.Read(v.dwPanelDamageStatus);
            bs.Read(v.byteLightDamageStatus);
            bs.Read(v.byteTireDamageStatus);
            bs.Read(v.byteAddSiren);
        }
        if (bs.GetNumberOfUnreadBits() >= 184) {
            uint8_t mods[14] = {};
            uint8_t remap = 0;
            bs.Read(reinterpret_cast<char*>(mods), 14);
            bs.Read(remap);
            bs.Read(v.cColor1);
            bs.Read(v.cColor2);
            unsigned n = 0;
            for (uint8_t mod : mods) {
                if (mod && n < 2) v.byteModSlots[n++] = static_cast<uint16_t>(mod) + 1000u;
            }
        }
        BRFinishVehicleSpawn(v);
        CNetGame::SetVehicleModel(vehicleId, model);
        CrashGuard::FullLog("VEH ADD -> BR172 id=%u model=%d pos=%.1f,%.1f,%.1f rot=%.1f col=%u,%u hp=%.1f c=%08X,%08X",
            (unsigned)vehicleId, (int)model, px, py, pz, rot, (unsigned)v.aColor1, (unsigned)v.aColor2, health,
            (unsigned)v.cColor1, (unsigned)v.cColor2);
        RPCParameters converted = *p;
        converted.input = reinterpret_cast<unsigned char*>(&v);
        converted.numberOfBitsOfData = static_cast<unsigned int>(sizeof(v) * 8u);
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E255C))(&converted);
    }

}

namespace
{
    using TextDrawConverter = bool (*)(const std::uint8_t*, std::uint32_t, std::vector<std::uint8_t>&);

    void AdaptTextDraw(const char* operation, uintptr_t offset, RPCParameters* params,
                       TextDrawConverter convert)
    {
        std::vector<std::uint8_t> payload;
        if (!params || !convert(params->input, params->numberOfBitsOfData, payload)) {
            static unsigned int rejected = 0;
            if (rejected++ < 16u)
                CrashGuard::BRLog(ANDROID_LOG_WARN, "BRTextDraw", "Reject %s: bits=%u",
                    operation, params ? params->numberOfBitsOfData : 0u);
            return;
        }
        const uintptr_t handler = OrGameRpc(offset);
        if (!handler) return;
        const auto logicalBits = static_cast<unsigned int>(payload.size() * 8u);
        payload.push_back(0); 
        RPCParameters converted = *params;
        converted.input = payload.data();
        converted.numberOfBitsOfData = logicalBits;
        reinterpret_cast<void (*)(RPCParameters*)>(handler)(&converted);
    }

    void ShowTextDrawSamp(RPCParameters* p) {
        AdaptTextDraw("show", 0x30E49F0u, p, TextDrawProtocol::Show);
    }
    void HideTextDrawSamp(RPCParameters* p) {
        AdaptTextDraw("hide", 0x30E4DE0u, p, TextDrawProtocol::Hide);
    }
    void EditTextDrawSamp(RPCParameters* p) {
        AdaptTextDraw("edit", 0x30E4EACu, p, TextDrawProtocol::Edit);
    }
    void SelectTextDrawSamp(RPCParameters* p) {
        AdaptTextDraw("select", 0x30E5114u, p, TextDrawProtocol::Select);
    }
}

namespace
{
    int g_rpcMaxHealth = 210;            
    int g_rpcMaxArmour = 211;            
    int g_rpcVehicleNitro = 217;         
    int g_rpcEntityOutline = 212;        
    int g_rpcRadioStream = 213;          
    int g_rpcUpdateLabel = 214;          
    int g_rpcActorAttachedObject = 215;  
    int g_rpcDialogEx = 216;
    int g_rpcInitGameBR = BR_RPC_InitGame;
    int g_rpcTurnLightsSamp = 97;
    void TurnLightsSyncSamp(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 56u) return;
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        uint32_t action = 0;
        uint16_t vehicleId = 0;
        uint8_t mode = 0;
        if (!in.Read(action) || !in.Read(vehicleId) || !in.Read(mode)) return;
        static unsigned s_turnLog = 0;
        if (s_turnLog++ < 40u) {
            const unsigned bytes = (p->numberOfBitsOfData + 7u) / 8u;
            char hex[16 * 3 + 1] = {};
            for (unsigned i = 0; i < bytes && i < 16u; ++i) snprintf(hex + i * 3, 4, "%02X ", p->input[i]);
            CrashGuard::FullLog("TURN IN bits=%u raw=%s action=%u vid=%u mode=%u", p->numberOfBitsOfData, hex, action, (unsigned)vehicleId, (unsigned)mode);
        }
        if (action != 3u || vehicleId == 0 || vehicleId >= 2000 || mode > 3) return;
        CNetGame::ApplyRemoteTurnLights(vehicleId, mode);
    }
    
    int g_rpcCompat34 = 34;
    int g_rpcCompat58 = 58;
    int g_rpcCompat60 = 60;
    int g_rpcCompat151 = 151;
    int g_rpcCompat255 = 255;
    void TraceCompatRpc(RPCParameters* p)
    {
        static unsigned s_logged = 0;
        if (s_logged >= 80) return;
        ++s_logged;
        const unsigned bytes = p && p->input ? (p->numberOfBitsOfData + 7u) / 8u : 0u;
        char hex[16 * 3 + 1] = {};
        for (unsigned i = 0; i < bytes && i < 16u; ++i)
            snprintf(hex + i * 3, 4, "%02X ", p->input[i]);
        CrashGuard::FullLog("RPC compat bits=%u bytes=%u data=%s", p ? p->numberOfBitsOfData : 0u, bytes, hex);
    }

    uintptr_t GameHandler(uintptr_t arm32_thumb, uintptr_t arm64)
    {
        (void)arm32_thumb;
        return OrGameRpc(arm64);
    }
    
    void DamageVehicleToGame(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 96u) {
            return;
        }
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        uint16_t vehicle = 0;
        uint32_t panels = 0, doors = 0;
        uint8_t lights = 0, tires = 0;
        if (!in.Read(vehicle) || !in.Read(panels) || !in.Read(doors) || !in.Read(lights) || !in.Read(tires)) {
            return;
        }
        RakNet::BitStream out;
        out.Write(vehicle);
        out.Write(panels);
        out.Write(doors);
        out.Write(static_cast<uint16_t>(lights));
        out.Write(static_cast<uint16_t>(tires));
        RPCParameters converted = *p;
        converted.input = out.GetData();
        converted.numberOfBitsOfData = out.GetNumberOfBitsUsed();
        reinterpret_cast<void(*)(RPCParameters*)>(GameHandler(0x0, 0x30E707C))(&converted);
    }

    void SetPlayerAttachedObjectToGame(RPCParameters* p)
    {
        if (!p || !p->input || p->numberOfBitsOfData < 49u) {
            return;
        }
        RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
        uint16_t playerId = 0;
        uint32_t slot = 0;
        bool create = false;
        if (!in.Read(playerId) || !in.Read(slot) || !in.Read(create) || playerId >= 1504u || slot >= 10u) {
            return;
        }
        uint32_t model = 0, bone = 0;
        float values[9] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f};
        if (create) {
            if (!in.Read(model) || !in.Read(bone)) {
                return;
            }
            for (float& value : values) {
                if (!in.Read(value) || !std::isfinite(value)) {
                    return;
                }
            }
        }
        RakNet::BitStream out;
        out.Write(playerId);
        out.Write(slot);
        out.Write(create);
        out.Write(model);
        out.Write(bone);
        for (float value : values) {
            out.Write(value);
        }
        out.Write(static_cast<uint8_t>(0));
        RPCParameters converted = *p;
        converted.input = out.GetData();
        converted.numberOfBitsOfData = out.GetNumberOfBitsUsed();
        reinterpret_cast<void(*)(RPCParameters*)>(GameHandler(0x0, 0x31288A0))(&converted);
    }

    void ScmEventToGame(RPCParameters* p)
    {
        
        
        
        if (p && p->input && p->numberOfBitsOfData >= 144u) {
            RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
            uint16_t player = 0;
            uint32_t event = 0, vehicle = 0, component = 0;
            if (in.Read(player) && in.Read(event) && in.Read(vehicle) && in.Read(component) &&
                event == 2u && vehicle != 0u && vehicle < 2000u) {
                const uint8_t level = OrNitroLevelFromComponent(component);
                if (level) {
                    OrApplyVehicleNitro(p, static_cast<uint16_t>(vehicle), level);
                    return;
                }
            }
        }
        reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x312F97C))(p);
    }

    void RemoveComponentToGame(RPCParameters* p)
    {
        
        if (p && p->input && p->numberOfBitsOfData >= 32u) {
            RakNet::BitStream in(p->input, (p->numberOfBitsOfData + 7u) / 8u, false);
            uint16_t vehicle = 0, component = 0;
            if (in.Read(vehicle) && in.Read(component) && vehicle != 0u && vehicle < 2000u &&
                OrNitroLevelFromComponent(component)) {
                OrApplyVehicleNitro(p, vehicle, 0);
                return;
            }
        }
        reinterpret_cast<void(*)(RPCParameters*)>(GameHandler(0x0, 0x30E68D0))(p);
    }

    void RegisterGameExtraRPCs(RakClientInterface* pInterface)
    {
        using Handler = void (*)(RPCParameters*);
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcMaxHealth, reinterpret_cast<Handler>(GameHandler(0x0, 0x312FC84)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcMaxArmour, reinterpret_cast<Handler>(GameHandler(0x0, 0x312FD78)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcVehicleNitro, reinterpret_cast<Handler>(GameHandler(0x0, 0x3125BD4)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcEntityOutline, reinterpret_cast<Handler>(GameHandler(0x0, 0x312EEB0)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcRadioStream, reinterpret_cast<Handler>(GameHandler(0x0, 0x30E447C)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcUpdateLabel, reinterpret_cast<Handler>(GameHandler(0x331009, 0x0)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcActorAttachedObject, reinterpret_cast<Handler>(GameHandler(0x3358E9, 0x0)));
        pInterface->RegisterAsRemoteProcedureCall(&g_rpcDialogEx, ShowDialogExNew);
        
        pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetObjectPos, reinterpret_cast<Handler>(GameHandler(0x0, 0x30E954C)));
        pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrRemoveComponent, RemoveComponentToGame);
        pInterface->RegisterAsRemoteProcedureCall(&RPC_DamageVehicle, DamageVehicleToGame);
    }
}

uint8_t OrNitroLevelFromComponent(uint32_t componentId)
{
    switch (componentId) {
        case 1009: return 1;   
        case 1008: return 2;   
        case 1010: return 3;   
    }
    return 0;
}

void OrApplyVehicleNitro(const RPCParameters* tmpl, uint16_t vehicleId, uint8_t level)
{
    if (vehicleId == 0 || vehicleId >= 2000 || level > 3) {
        return;
    }
    const uintptr_t handler = GameHandler(0x0, 0x3125BD4);
    if (!handler) {
        return;
    }
    RakNet::BitStream out;
    out.Write(vehicleId);
    out.Write(level);
    RPCParameters params {};
    if (tmpl) {
        params = *tmpl;
    }
    params.input = out.GetData();
    params.numberOfBitsOfData = out.GetNumberOfBitsUsed();
    params.replyToSender = nullptr;
    reinterpret_cast<void(*)(RPCParameters*)>(handler)(&params);
}

void RegisterRPCs(RakClientInterface* pInterface)
{
  if (!pInterface) {
      return;
  }
  
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrMoveObject, ((void (*)(RPCParameters*))(OrGameRpc(0x312F794))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetVehicleZAngle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E69C8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerColor, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7BBC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetCameraPos, ((void (*)(RPCParameters*))(OrGameRpc(0x30E54E8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetRaceCheckpoint, ((void (*)(RPCParameters*))(OrGameRpc(0x3128300))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_StopAudioStream, ((void (*)(RPCParameters*))(OrGameRpc(0x3129CDC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetCameraLookAt, ((void (*)(RPCParameters*))(OrGameRpc(0x30E55EC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrVehicleParams, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA614))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrAddGangZone, TraceAddGangZone);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerSkin, ((void (*)(RPCParameters*))(OrGameRpc(0x30E583C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_UpdateScoresPingsIPs, ((void (*)(RPCParameters*))(OrGameRpc(0x3129718))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrResetPlayerWeapons, ((void (*)(RPCParameters*))(OrGameRpc(0x30E3864))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDetachTrailerFromVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x312FBB4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrFlashGangZone, TraceFlashGangZone);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ConnectionRejected, ((void (*)(RPCParameters*))(OrGameRpc(0x30E1040))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ServerQuit, ((void (*)(RPCParameters*))(OrGameRpc(0x30E0768))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetVehicleVelocity, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6ABC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_Weather, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6E08))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrResetMoney, ((void (*)(RPCParameters*))(OrGameRpc(0x30E650C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerHealth, ((void (*)(RPCParameters*))(OrGameRpc(0x30E61CC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrStopObject, ((void (*)(RPCParameters*))(OrGameRpc(0x30E969C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetVehiclePos, ((void (*)(RPCParameters*))(OrGameRpc(0x30E67AC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetVehicleHealth, ((void (*)(RPCParameters*))(OrGameRpc(0x30E66C4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrClearPlayerAnimations, ((void (*)(RPCParameters*))(OrGameRpc(0x31278EC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetActorFacingAngle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E75F8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerArmour, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6294))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDisableMapIcon, ((void (*)(RPCParameters*))(OrGameRpc(0x31287A8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScmEvent, ScmEventToGame);   
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrApplyPlayerAnimation, ((void (*)(RPCParameters*))(OrGameRpc(0x31272BC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldPlayerDeath, ((void (*)(RPCParameters*))(OrGameRpc(0x30E365C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetCheckpoint, ((void (*)(RPCParameters*))(OrGameRpc(0x31280D0))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrClearActorAnimations, ((void (*)(RPCParameters*))(OrGameRpc(0x3127FAC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrRemovePlayerFromVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6610))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrTogglePlayerSpectating, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA320))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrStopFlashGangZone, ((void (*)(RPCParameters*))(OrGameRpc(0x312F6C8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_EnterVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E344C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ShowActor, ((void (*)(RPCParameters*))(OrGameRpc(0x30E71C0))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetObjectRotation, ((void (*)(RPCParameters*))(OrGameRpc(0x30E976C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerPosFindZ, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7F30))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrInterpolateCamera, ((void (*)(RPCParameters*))(OrGameRpc(0x312F190))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetActorHealth, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7410))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_InitGame, InitGameNew);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcInitGameBR, InitGameNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrGivePlayerWeapon, ((void (*)(RPCParameters*))(OrGameRpc(0x30E3BF4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrAttachTrailerToVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x312FACC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetTimeEx, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6F94))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetWeaponAmmo, ((void (*)(RPCParameters*))(OrGameRpc(0x30E3CD4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrHaveSomeMoney, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6440))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerWantedLevel, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7E38))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDialogBox, ShowDialogNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerVelocity, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6BD4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetMapIcon, ((void (*)(RPCParameters*))(OrGameRpc(0x31285B0))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldVehicleAdd, TraceWorldVehicleAdd);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDestroyObject, ((void (*)(RPCParameters*))(OrGameRpc(0x30E9320))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrLinkVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6528))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ClientMessage, ClientMessageNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerFacingAngle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E56EC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_DisableCheckpoint, ((void (*)(RPCParameters*))(OrGameRpc(0x312828C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrShowTextDraw, ShowTextDrawSamp);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldTime, ((void (*)(RPCParameters*))(OrGameRpc(0x30E6ED0))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_PlayAudioStream, ((void (*)(RPCParameters*))(OrGameRpc(0x3129870))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetArmedWeapon, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA8B8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldVehicleRemove, SafeWorldVehicleRemove);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrApplyActorAnimation, ((void (*)(RPCParameters*))(OrGameRpc(0x3127A3C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldPlayerRemove, SafeWorldPlayerRemove);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ExitVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E3568))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_DisableRaceCheckpoint, ((void (*)(RPCParameters*))(OrGameRpc(0x312853C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_Pickup, PickupNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSelectTextDraw, SelectTextDrawSamp);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ChatBubble, ChatBubbleNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetInterior, ((void (*)(RPCParameters*))(OrGameRpc(0x30E60F8))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrHideTextDraw, HideTextDrawSamp);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCreateExplosion, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7908))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_SetActorPos, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7500))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_HideActor, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7354))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrPlayerSpectatePlayer, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA3F4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrEditTextDraw, EditTextDrawSamp);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrPutPlayerInVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30E635C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCreate3DTextLabel, SafeCreate3DTextLabel);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetSpawnInfo, ((void (*)(RPCParameters*))(OrGameRpc(0x30E52A4))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetCameraBehindPlayer, ((void (*)(RPCParameters*))(OrGameRpc(0x30E60C0))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerPos, ((void (*)(RPCParameters*))(OrGameRpc(0x30E372C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_DestroyPickup, DestroyPickupNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrVehicleParamsEx, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA71C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrTogglePlayerControllable, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7A38))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrPlayerSpectateVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x30EA504))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ServerJoin, ((void (*)(RPCParameters*))(OrGameRpc(0x30E03DC))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrRemoveGangZone, ((void (*)(RPCParameters*))(OrGameRpc(0x312F518))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_WorldPlayerAdd, ((void (*)(RPCParameters*))(OrGameRpc(0x30E0A64))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_RequestSpawn, RequestSpawnNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDisplayGameText, GameTextNew);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerName, ((void (*)(RPCParameters*))(OrGameRpc(0x30E7D34))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrSetPlayerAttachedObject, SetPlayerAttachedObjectToGame);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCustomizeVehicle, ((void (*)(RPCParameters*))(OrGameRpc(0x312A034))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCommonStuff, CommonStuffLogged);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcCompat34, TraceCompatRpc);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcCompat58, TraceCompatRpc);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcCompat60, TraceCompatRpc);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcCompat151, TraceCompatRpc);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcCompat255, TraceCompatRpc);
  pInterface->RegisterAsRemoteProcedureCall(&g_rpcTurnLightsSamp, TurnLightsSyncSamp);
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCreateObject, ((void (*)(RPCParameters*))(OrGameRpc(0x30E804C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrCreateWayPoint, (void (*)(RPCParameters*))((OrGameRpc(0x30E425C))));
  pInterface->RegisterAsRemoteProcedureCall(&RPC_ScrDestroyWayPoint, (void (*)(RPCParameters*))((OrGameRpc(0x30E43C0))));
  RegisterGameExtraRPCs(pInterface);
}






void InteractionProbeTick()
{
    if (!g_probe.active) return;
    const int64_t now = ProbeNowMs();
    if (now < g_probe.nextMs) return;
    const int n = static_cast<int>(sizeof(kProbeIds));
    if (g_probe.idx >= 0) SendInteractionList(g_probe.params, kProbeIds[g_probe.idx], false);
    g_probe.idx = (g_probe.idx + 1) % n;
    SendInteractionList(g_probe.params, kProbeIds[g_probe.idx], true);
    g_probe.nextMs = now + 3000;
}

void OrPendingChatTick()
{
    if (!CGameAPI::m_address || g_pendingChat.empty()) return;
    if (CNetGame::GetGameState() != GAMESTATE_CONNECTED) return;
    const uintptr_t base = CGameAPI::m_address;
    const uintptr_t lock1Addr = base + 0xbbc1dd4u;
    const uintptr_t lock2Addr = base + 0xbbc1dd8u;
    if (!CGameAPI::IsEngineRange(lock1Addr, 1, false) || !CGameAPI::IsEngineRange(lock2Addr, 1, false)) return;
    const uint8_t lock1 = *reinterpret_cast<volatile uint8_t*>(lock1Addr);
    const uint8_t lock2 = *reinterpret_cast<volatile uint8_t*>(lock2Addr);
    if (lock1 || lock2) {
        static unsigned s_lockLog = 0;
        if (s_lockLog < 5) { ++s_lockLog; CrashGuard::FullLog("CHAT wait locks=%u,%u pending=%u", lock1, lock2, (unsigned)g_pendingChat.size()); }
        return;
    }
    using ChatDisplayFn = void (*)(uint32_t, const char*);
    auto display = reinterpret_cast<ChatDisplayFn>(base + 0xcef8d8u);
    while (!g_pendingChat.empty()) {
        PendingChatMsg msg = std::move(g_pendingChat.front());
        g_pendingChat.erase(g_pendingChat.begin());
        static unsigned s_dispLog = 0;
        if (s_dispLog < 6) { ++s_dispLog; CrashGuard::FullLog("CHAT display color=%08X %.80s", (unsigned)msg.color, msg.text.c_str()); }
        display(__builtin_bswap32(msg.color), msg.text.c_str());
    }
}

void OrShowFailureChat(const char* text)
{
    if (!text || !CGameAPI::m_address) return;
    const uintptr_t addr = CGameAPI::m_address + 0xcef8d8u;
    if (!CGameAPI::IsEngineRange(addr, 4, true)) return;
    using ChatDisplayFn = void (*)(uint32_t, const char*);
    reinterpret_cast<ChatDisplayFn>(addr)(0xFFFFFFFFu, text);
    CrashGuard::FullLog("FAILURE CHAT shown: %s", text);
}

void OrForcePlayerControllable()
{
    if (!g_forceControlsAtMs || !CGameAPI::m_address) return;
    timespec ts {}; clock_gettime(CLOCK_MONOTONIC, &ts);
    const uint64_t now = uint64_t(ts.tv_sec) * 1000ULL + uint64_t(ts.tv_nsec) / 1000000ULL;
    if (now < g_forceControlsAtMs) return;
    if (CNetGame::GetGameState() != GAMESTATE_CONNECTED) return;
    uint8_t value = 1;
    RPCParameters p {};
    p.input = &value;
    p.numberOfBitsOfData = 8;
    reinterpret_cast<void(*)(RPCParameters*)>(OrGameRpc(0x30E7A38))(&p);
    ++g_forceControlsTries;
    CrashGuard::FullLog("FORCE TogglePlayerControllable(1) try=%d", g_forceControlsTries);
    if (g_forceControlsTries >= 3) g_forceControlsAtMs = 0;
    else g_forceControlsAtMs = now + 500;
}
