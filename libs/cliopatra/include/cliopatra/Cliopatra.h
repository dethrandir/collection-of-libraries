/*
 * Cliopatra.h - Header for the Cliopatra command-line argument parser
 *
 * Cliopatra is a lightweight and customizable C++ command-line argument parser.
 * - Supports booleans, strings, integers, doubles, and chars
 * - Handles both short (-v) and long (--verbose) flags
 * - Accepts --flag value and --flag=value syntaxes
 * - Multilingual true/false keyword support (yes, no, evet, hayır, 1, 0, ...)
 * - Results are returned as a std::map<std::string, std::variant<...>>
 *
 * Example usage:
 *   Cliopatra cliopatra;
 *   cliopatra.addOption("v", "verbose", Cliopatra::Option::bool_o);
 *   auto results = cliopatra.parse(argc, argv);
 *
 * See examples/basic_example.cpp for a full example.
 */
#pragma once
#include <string>
#include <vector>
#include <variant>
#include <map>

class Cliopatra {
public:
    // Supported option types
    enum class Option {
        bool_o,    // Boolean flag
        string_o,  // String value
        int_o,     // Integer value
        double_o,  // Double/float value
        char_o,    // Single character value

        multi_bool_o, // Multiple boolean values
        multi_string_o, // Multiple string values
        multi_int_o, // Multiple integer values (not implemented yet)
        multi_double_o, // Multiple double values (not implemented yet)
        multi_char_o, // Multiple character values (not implemented yet)
        // Add more types as needed
    };

    // Structure to hold option metadata
    struct OptionData {
        std::string shortName; // Short flag, e.g. "v"
        std::string name;      // Long flag, e.g. "verbose"
        Option type;           // Option type
    };

    // Constructor
    Cliopatra();
    // Add a new option definition
    void addOption(std::string shortName, std::string name, Option opt);
    // Variant type for parsed values
    using parsedValue = std::variant<bool, std::string, int, double, char, std::vector<std::string>, std::vector<bool>, std::vector<int>, std::vector<double>, std::vector<char>>;
    // Map type for parsed results: option name -> value
    using ParsedMap = std::map<std::string, parsedValue>;
    // Parse command-line arguments
    ParsedMap parse(int argc, char** argv);

private:
    // Internal struct for true/false keyword sets
    struct BoolStrings {
        static const std::vector<std::string> TRUE_VALUES;  // Accepted true values
        static const std::vector<std::string> FALSE_VALUES; // Accepted false values
    };
    // List of all defined options
    std::vector<OptionData> options;
    // Generate all possible flag representations for an option
    std::vector<std::string> getPossibleFlags(const OptionData& option) const;
    // Parse a string as a boolean value
    bool parseBool(std::string input, bool strict);
    // Store argc/argv for internal use
    int argc;
    char** argv;
};