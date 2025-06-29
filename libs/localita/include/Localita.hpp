/*

                            LOCALITA 
    -inimal and lightweight localization system for C++ projects.-

    
*/

//Localita.hpp

#pragma once

#include <string>
#include <unordered_map>

class Localita {
public:

    Localita(){

    }

    bool init();
    bool setLocale();
    bool load();
    bool reload();

    bool listLanguages();
    
    bool getText();

private:
    std::string currentLocale;
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> locales;

};