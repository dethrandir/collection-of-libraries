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

    auto parsed = cliopatra.parse(argc, argv);
    for (const auto& option : parsed) {
        const auto& key = option.first;
        const auto& value = option.second;
        // output only basic types, skip multi-value types
        // std::visit is used to handle the variant type and print the value
        // Note: This will only print the value if it is one of the basic types
        // If you want to handle multi-value types, try multi_example.cpp
        std::visit([&key](const auto& val) {
            using T = std::decay_t<decltype(val)>;
            if constexpr (
                std::is_same_v<T, bool> ||
                std::is_same_v<T, std::string> ||
                std::is_same_v<T, int> ||
                std::is_same_v<T, double> ||
                std::is_same_v<T, char>
            ) {
                std::cout << "Option: " << key << " = " << val << std::endl;
            }
        }, value);
    }
    return 0;
}
