#pragma once
#include <string>
#include <optional>
#include <utility>

namespace Types{
    struct Preferences{
        bool enableLowercase = true;
        bool enableUppercase = true;
        bool enableNumbers = true;
        bool enableSymbols = true;
        bool enforceSelectedCharsets = false;
        size_t passwordLength;
    };
}