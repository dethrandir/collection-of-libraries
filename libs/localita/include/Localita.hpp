/*

                            LOCALITA 
    -inimal and lightweight localization system for C++ projects.-

    
*/

//Localita.hpp

#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class Localita {
public:

    Localita(){

    }

    bool init();
    void reset();

    void setLocalePath(const std::string& path);
    void setFallbackLocale(const std::string& locale);

    void setLocale(const std::string& localeCode);

    bool loadFallback();

    bool load(const std::string& localeCode);
    bool load();
    bool reload();
    bool reload(const std::string& localeCode);

    bool cacheAll();
    void clearCache();

    bool loadFromCache(const std::string& localeCode);
    bool loadFromCache();
    bool reloadFromCache(const std::string& localeCode);
    bool reloadFromCache();

    std::vector<std::string> listLocales();
    std::string listLocalesString();
    
    std::string getText(const std::string& textName);

    bool isLoaded() const;
    bool isCached(const std::string& localeCode) const;
    bool hasText(const std::string& textKey) const;

    std::vector<std::string> getAllKeys() const;
    std::unordered_map<std::string, std::string> dumpCurrent() const;

private:
    std::string localesPath;
    std::string currentLocale;

    std::string fallbackLocale;

    std::unordered_map<std::string, std::string> selectedLocale;
    std::vector<std::string> availableLocales;
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> locales;

};