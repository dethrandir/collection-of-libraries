/*
 * basic_example.cpp - Example usage of Cliopatra
 *
 * This file demonstrates how to use the Cliopatra command-line argument parser.
 *
 * - Supported argument types: bool, string, int, double, char
 * - Short and long flag support: -v, --verbose, -n, --name, etc.
 * - Supports both --flag value and --flag=value syntax
 * - Multilingual true/false keywords (e.g., yes, no, evet, hayır, 1, 0, ...)
 *
 * Example command to test:
 *   ./cliopatra --verbose true --name=Cleopatra -i 42 --double=3.14 -c X
 *
 * Example output:
 *   Option: verbose = 1
 *   Option: name = Cleopatra
 *   Option: integer = 42
 *   Option: double = 3.14
 *   Option: char = X
 *
 * You can try your own tests by running the binary with different arguments in your terminal.
 *
 * Output: std::visit is used to print the value inside the variant automatically.
 */

#include "../include/cliopatra/Cliopatra.h"
#include <iostream>

int main(int argc, char** argv) {
    Cliopatra cliopatra;
    cliopatra.addOption("v", "verbose", Cliopatra::Option::bool_o);
    cliopatra.addOption("n", "name", Cliopatra::Option::string_o);
    cliopatra.addOption("i", "integer", Cliopatra::Option::int_o);
    cliopatra.addOption("d", "double", Cliopatra::Option::double_o);
    cliopatra.addOption("c", "char", Cliopatra::Option::char_o);
    cliopatra.addOption("ms", "multi_string", Cliopatra::Option::multi_string_o);
    cliopatra.addOption("mb", "multi_bool", Cliopatra::Option::multi_bool_o);
    cliopatra.addOption("mi", "multi_int", Cliopatra::Option::multi_int_o);
    cliopatra.addOption("md", "multi_double", Cliopatra::Option::multi_double_o);
    cliopatra.addOption("mc", "multi_char", Cliopatra::Option::multi_char_o);

    auto parsed = cliopatra.parse(argc, argv);
    std::cout << "[DEBUG] Parsed map size: " << parsed.size() << std::endl;
    for (const auto& option : parsed) {
        std::cout << "[DEBUG] Key: " << option.first << std::endl;
        const auto& key = option.first;
        const auto& value = option.second;
        std::cout << "Option: " << key << " = ";
        std::visit([](const auto& val) {
            using T = std::decay_t<decltype(val)>;
            if constexpr (std::is_same_v<T, std::vector<std::string>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << val[i];
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else if constexpr (std::is_same_v<T, std::vector<bool>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << (val[i] ? "true" : "false");
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else if constexpr (std::is_same_v<T, std::vector<int>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << val[i];
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else if constexpr (std::is_same_v<T, std::vector<double>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << val[i];
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else if constexpr (std::is_same_v<T, std::vector<char>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << "'" << val[i] << "'";
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else {
                std::cout << val;
            }
        }, value);
        std::cout << std::endl;
    }
    return 0;
}
