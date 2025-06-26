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
    };

    enum class LengthMode {
        Default,
        Fixed,
        RandomRange
    };

    struct Config{
        LengthMode lengthMode = LengthMode::Default;
        int length = 0; // final password length
        std::optional<std::pair<int, int>> randomRange; // random length range (if applicable)
        std::optional<int> fixedLength; // fixed length (if applicable)
    };

    struct Output{
        int length = 0;
        double entropy = 0.0;
        std::string password;
    };

    enum class LogType {
        Error,
        Warning,
        Info,
    };

    enum class Section {
        Help,
        Version,
        Output,
        Product
    };
}