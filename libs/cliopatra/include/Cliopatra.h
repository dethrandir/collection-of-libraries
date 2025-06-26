#pragma once
#include <string>
#include <vector>
#include <variant>
#include <map>

class Cliopatra {
public:
    enum class Option {
        bool_o,
        string_o,
        int_o,
        double_o,
        char_o,
    };

    struct OptionData {
        std::string shortName;
        std::string name;
        Option type;
    };

    Cliopatra();
    void addOption(std::string shortName, std::string name, Option opt);
    using parsedValue = std::variant<bool, std::string, int, double, char>;
    using ParsedMap = std::map<std::string, parsedValue>;
    ParsedMap parse(int argc, char** argv);

private:
    struct BoolStrings {
        static const std::vector<std::string> TRUE_VALUES;
        static const std::vector<std::string> FALSE_VALUES;
    };
    std::vector<OptionData> options;
    std::vector<std::string> getPossibleFlags(const OptionData& option) const;
    bool parseBool(std::string input, bool strict);
    int argc;
    char** argv;
};