// by reqtv & larevisegod
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace EngineProfile
{
inline bool MatchesNote(const unsigned char* notes, size_t size,
                        const unsigned char* expected, size_t expectedSize)
{
    size_t cursor = 0;
    while (size - cursor >= 12) {
        uint32_t nameSize, descSize, type;
        std::memcpy(&nameSize, notes + cursor, 4);
        std::memcpy(&descSize, notes + cursor + 4, 4);
        std::memcpy(&type, notes + cursor + 8, 4);
        cursor += 12;
        const uint64_t nameAligned = (uint64_t(nameSize) + 3) & ~uint64_t(3);
        const uint64_t descAligned = (uint64_t(descSize) + 3) & ~uint64_t(3);
        if (nameAligned > size - cursor || descAligned > size - cursor - nameAligned)
            return false;
        if (type == 3 && nameSize == 4 && descSize == expectedSize &&
            std::memcmp(notes + cursor, "GNU", 4) == 0 &&
            std::memcmp(notes + cursor + nameAligned, expected, expectedSize) == 0)
            return true;
        cursor += static_cast<size_t>(nameAligned + descAligned);
    }
    return false;
}

#if defined(__aarch64__)

inline constexpr unsigned char BuildId[] = {0x54,0xf0,0x41,0xe4,0x6c,0x97,0x9f,0xd0,0x25,0x18,0x23,0x0e,0xee,0x95,0x45,0x19,0x21,0xca,0xf9,0x49};
inline constexpr unsigned char BuildId2[] = {0x54,0xf0,0x41,0xe4,0x6c,0x97,0x9f,0xd0,0x25,0x18,0x23,0x0e,0xee,0x95,0x45,0x19,0x21,0xca,0xf9,0x49};
#else

inline constexpr unsigned char BuildId[] = {0x10, 0xe6, 0xf1, 0x09, 0xed, 0x6e, 0x20, 0xd9, 0x55, 0x37, 0xeb, 0x72, 0xdc, 0x75, 0x11, 0xbb, 0x7e, 0x44, 0x7d, 0x25};
inline constexpr unsigned char BuildId2[] = {0x10, 0xe6, 0xf1, 0x09, 0xed, 0x6e, 0x20, 0xd9, 0x55, 0x37, 0xeb, 0x72, 0xdc, 0x75, 0x11, 0xbb, 0x7e, 0x44, 0x7d, 0x25};
#endif
}

