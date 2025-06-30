#include "../include/Localita.hpp"

#include <iostream>
#include <unordered_map>
#include <string>

int main()
{

    Localita loc;

    loc.setLocalePath("../locales");
    loc.setFallbackLocale("fallback");
    
    if(!loc.init()) {
        std::cerr << "Cant initalize Localita!\n";
    }

    loc.setLocale("tr");
    loc.load();

    std::cout << loc.getText("TEXT_GREETING") << std::endl;

}