#include "../include/Cliopatra.h"

#include <iostream>

int main(int argc, char** argv) {


    Cliopatra cliopatra;
    cliopatra.addOption("v", "verbose", Cliopatra::Option::bool_o);
    cliopatra.addOption("n", "name", Cliopatra::Option::string_o);
    cliopatra.addOption("i", "integer", Cliopatra::Option::int_o);

    
    for (const auto& option : cliopatra.parse(argc, argv)) {
        const auto& key = option.first;
        const auto& value = option.second;

        std::cout << "Option: " << key << " = ";
        std::visit([](const auto& val) { std::cout << val; }, value);
        std::cout << std::endl;
    }

    return 0;
}