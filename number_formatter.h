// by reqtv & larevisegod
#pragma once

#include <string>

namespace BR {



inline std::string FormatWithSeparators(long long value)
{
    if (value < 0) {
        return "-" + FormatWithSeparators(-value);
    }
    std::string digits = std::to_string(value);
    std::string out;
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (count != 0 && count % 3 == 0) {
            out = '.' + out;
        }
        out = digits[i] + out;
        ++count;
    }
    return out;
}


inline std::string FormatMoney(double value)
{
    if (value < 0) {
        return "-" + FormatMoney(-value);
    }
    return FormatWithSeparators(static_cast<long long>(value));
}


inline std::string FormatNumber(double value)
{
    if (value < 0) {
        return "-" + FormatNumber(-value);
    }
    const double rounded = (value - static_cast<long long>(value)) >= 0.5
        ? static_cast<double>(static_cast<long long>(value) + 1)
        : static_cast<double>(static_cast<long long>(value));
    return FormatWithSeparators(static_cast<long long>(rounded));
}

} 
