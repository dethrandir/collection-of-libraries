#include "../include/Cliopatra.h"
#include <algorithm>
#include <string>
#include <vector>
#include <variant>
#include <map>

Cliopatra::Cliopatra() {
    // Constructor implementation can be added here
}

void Cliopatra::addOption(std::string shortName, std::string name, Option opt){
    OptionData data;
    data.shortName = shortName;
    data.name = name;
    data.type = opt;
    options.push_back(data);
}

Cliopatra::ParsedMap Cliopatra::parse(int argc, char** argv) {


    ParsedMap results;

    for (int i = 0; i < argc; i++){
        std::string arg = argv[i];
        std::string value;
        bool hasEquals = false;
        size_t eqPos = arg.find('=');
        if ((arg.rfind("--", 0) == 0 || arg.rfind("-", 0) == 0) && eqPos != std::string::npos) {
            value = arg.substr(eqPos + 1);
            arg = arg.substr(0, eqPos);
            hasEquals = true;
        }

    bool isNextLikelyAFlag = false;
        if (i + 1 < argc) {
            std::string next = argv[i + 1];
            for (const auto& opt : options) {
                if (next == opt.name || next == opt.shortName)
                    isNextLikelyAFlag = true;
        }
}

        for (const auto& option : options) {
            auto possibleFlags = getPossibleFlags(option);
            if (std::find(possibleFlags.begin(), possibleFlags.end(), arg) != possibleFlags.end()) {
                std::string key = option.name;
                switch (option.type) {
                    case Option::bool_o:
                        if (hasEquals) {
                            results[key] = parseBool(value, true);
                        } else if (i + 1 < argc && argv[i + 1][0] != '-' && !isNextLikelyAFlag) {
                            results[key] = parseBool(argv[i + 1], true);
                            i++;
                        } else {
                            results[key] = true;
                        }
                        break;
                    case Option::string_o:
                        if (hasEquals) {
                            results[key] = value;

                        }else if (i + 1 < argc && argv[i + 1][0] != '-' && !isNextLikelyAFlag) {
                            results[key] = std::string(argv[i + 1]);
                            i++;
                        }

                        break;
                    case Option::int_o:
                        if (hasEquals) {
                            results[key] = std::stoi(value);
                        } else if (i + 1 < argc && argv[i + 1][0] != '-' && !isNextLikelyAFlag) {
                            results[key] = std::stoi(argv[i + 1]);
                            i++;
                        }
                        break;
                    case Option::double_o:
                        if (hasEquals) {
                            results[key] = std::stod(value);
                        } else if (i + 1 < argc && argv[i + 1][0] != '-' && !isNextLikelyAFlag) {
                            results[key] = std::stod(argv[i + 1]);
                            i++;
                        }
                        break;
                    case Option::char_o:
                        if (hasEquals && !value.empty()) {
                            results[key] = value[0];
                        } else if (i + 1 < argc && argv[i + 1][0] != '-' && !isNextLikelyAFlag) {
                            results[key] = argv[i + 1][0];
                            i++;
                        }
                        break;
                }
            }
        }
    }
    return results;
}

std::vector<std::string> Cliopatra::getPossibleFlags(const OptionData& option) const {
    return {
        option.shortName,
        option.name,
        "--" + option.name,
        "-" + option.name,
        "--" + option.shortName,
        "-" + option.shortName
    };
}

bool Cliopatra::parseBool(std::string input, bool strict) {
    std::string lowerInput = input;
    std::transform(lowerInput.begin(), lowerInput.end(), lowerInput.begin(),
        [](unsigned char c){ return std::tolower(c); });
    lowerInput.erase(lowerInput.begin(), std::find_if(lowerInput.begin(), lowerInput.end(), 
        [](int ch) { return !std::isspace(ch); }));
    lowerInput.erase(std::find_if(lowerInput.rbegin(), lowerInput.rend(), 
        [](int ch) { return !std::isspace(ch); }).base(), lowerInput.end());
    if (std::find(BoolStrings::TRUE_VALUES.begin(), BoolStrings::TRUE_VALUES.end(), lowerInput) != BoolStrings::TRUE_VALUES.end()) {
        return true;
    }
    if (std::find(BoolStrings::FALSE_VALUES.begin(), BoolStrings::FALSE_VALUES.end(), lowerInput) != BoolStrings::FALSE_VALUES.end()) {
        return false;
    }
    if (!strict) {
        try {
            int num = std::stoi(lowerInput);
            return num != 0;
        } catch (...) {
        }
    }
    return false;
}

const std::vector<std::string> Cliopatra::BoolStrings::TRUE_VALUES = {
    "true", "1", "yes", "y", "on", "evet", "t", "+", "enable", "doğru", "var", "ok", "sure", "yeah", "aye", "sim", "si", "oui", "jawohl"
};
const std::vector<std::string> Cliopatra::BoolStrings::FALSE_VALUES = {
    "false", "0", "no", "n", "off", "hayır", "f", "-", "disable", "yanlış", "yok", "nope", "nah", "non", "nein", "não", "niet"
};