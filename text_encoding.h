// by reqtv & larevisegod
#pragma once
#include <cstddef>
#include <string>

namespace TextEncoding {

bool IsValidUtf8(const char* data, size_t length);

std::string ToUtf8(const char* data, size_t length);

std::string ToCp1251(const char* data, size_t length);

size_t Utf8PrefixBytes(const std::string& utf8, size_t maxBytes);
}

