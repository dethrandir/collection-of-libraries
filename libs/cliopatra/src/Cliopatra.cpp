#include <string>
#include <vector>
#include <algorithm>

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

    std::vector<OptionData> options;

    Cliopatra() {
        // Constructor implementation can be added here
        // This is where you would parse the command line arguments
        // and populate the options vector based on the provided arguments.
        
    }

    void addOption(std::string shortName, std::string name, Option opt){
        OptionData data;
        data.shortName = shortName;
        data.name = name;
        data.type = opt;
        options.push_back(data);
    }

    auto parse(int argc, char** argv) {
        this->argc = argc;
        this->argv = argv;

        // Here you would implement the logic to parse the command line arguments
        // and populate the options vector based on the provided arguments.

        for (int i = 0; i < argc; i++){
            auto arg = argv[i];

            for (const auto& option : options) {
                auto possibleFlags = getPossibleFlags(option);
                if (std::find(possibleFlags.begin(), possibleFlags.end(), arg) != possibleFlags.end()) {
                    // Handle the option based on its type
                    switch (option.type) {
                        case Option::bool_o:
                            // Handle boolean option
                            
                            break;
                        case Option::string_o:
                            // Handle string option
                            break;
                        case Option::int_o:
                            // Handle integer option
                            break;
                        case Option::double_o:
                            // Handle double option
                            break;
                        case Option::char_o:
                            // Handle char option
                            break;
                    }
                }
            }
        }

    }

private:
    struct BoolStrings {
        static const std::vector<std::string> TRUE_VALUES;
        static const std::vector<std::string> FALSE_VALUES;
    };

    std::vector<std::string> getPossibleFlags(const OptionData& option) const {
        return {
            option.shortName,
            option.name,
            "--" + option.name,
            "-" + option.name,
            "--" + option.shortName,
            "-" + option.shortName
        };
    }

    bool parseBool(std::string input, bool strict) {
        // Convert string to lowercase for case-insensitive comparison
        std::string lowerInput = input;
        std::transform(lowerInput.begin(), lowerInput.end(), lowerInput.begin(),
            [](unsigned char c){ return std::tolower(c); });
        // Trim leading and trailing whitespace
        lowerInput.erase(lowerInput.begin(), std::find_if(lowerInput.begin(), lowerInput.end(), 
            [](int ch) { return !std::isspace(ch); }));
        lowerInput.erase(std::find_if(lowerInput.rbegin(), lowerInput.rend(), 
            [](int ch) { return !std::isspace(ch); }).base(), lowerInput.end());
        // Valid true/false string sets
        // Check for matches using BoolStrings arrays
        if (std::find(BoolStrings::TRUE_VALUES.begin(), BoolStrings::TRUE_VALUES.end(), lowerInput) != BoolStrings::TRUE_VALUES.end()) {
            return true;
        }
        if (std::find(BoolStrings::FALSE_VALUES.begin(), BoolStrings::FALSE_VALUES.end(), lowerInput) != BoolStrings::FALSE_VALUES.end()) {
            return false;
        }
        // In non-strict mode, check for numeric values
        if (!strict) {
            try {
                int num = std::stoi(lowerInput);
                return num != 0;
            } catch (...) {
                // Ignore if not convertible to number
            }
        }
        // Default behavior for invalid input (could throw exception instead)
        return false;
    }

    int argc;
    char** argv;

};

// Dosya sonuna ekle:
const std::vector<std::string> Cliopatra::BoolStrings::TRUE_VALUES = {
    "true", "1", "yes", "y", "on", "evet", "t", "+", "enable", "doğru", "var", "ok", "sure", "yeah", "aye", "sim", "si", "oui", "jawohl"
};
const std::vector<std::string> Cliopatra::BoolStrings::FALSE_VALUES = {
    "false", "0", "no", "n", "off", "hayır", "f", "-", "disable", "yanlış", "yok", "nope", "nah", "non", "nein", "não", "niet"
};