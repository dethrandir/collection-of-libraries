 //localita.cpp
 
 #include "../include/Localita.hpp"
 #include "../include/FileUtils.hpp"
#include "Localita.hpp"

bool Localita::init(){
    try{
        if(FileUtils::checkDirectory(Localita::localesPath)){
            FileUtils::setCodes(Localita::localesPath, Localita::availableLocales);

            if (!fallbackLocale.empty()) {
                FileUtils::parseFile(localesPath, fallbackLocale, locales[fallbackLocale]);
            }
        }else {
            return false;
        }

    }catch(...){
        return false;
    }

    return true;
}

void Localita::reset() {
    currentLocale.clear();
    selectedLocale.clear();
    availableLocales.clear();
    locales.clear();
}

void Localita::setLocalePath(const std::string& path){

    Localita::localesPath = path;
}

void Localita::setFallbackLocale(const std::string& localeCode){
    Localita::fallbackLocale = localeCode;
}

void Localita::setLocale(const std::string& localeCode){
    Localita::currentLocale = localeCode;
}

bool Localita::loadFallback(){
    return FileUtils::parseFile(Localita::localesPath, Localita::fallbackLocale, Localita::locales[fallbackLocale]);
}

bool Localita::load(const std::string& localeCode) {
    Localita::currentLocale = localeCode;

    if (locales.find(localeCode) != locales.end()) {
        return loadFromCache(localeCode);
    }

    selectedLocale.clear();
    bool result = FileUtils::parseFile(localesPath, Localita::currentLocale, selectedLocale);

    if (result) {
        locales[localeCode] = selectedLocale;
        return true;
    }

    // fallback dene
    if (!fallbackLocale.empty() && locales.find(fallbackLocale) != locales.end()) {
        currentLocale = fallbackLocale;
        selectedLocale = locales[fallbackLocale];
        return true;
    }

    return false;
}

bool Localita::load() {
    if (currentLocale.empty()) {
        return false;
    }

    return load(Localita::currentLocale);
}

bool Localita::reload(const std::string& localeCode){
    Localita::selectedLocale.clear();

    return load(localeCode);
}

bool Localita::reload(){
    Localita::selectedLocale.clear();

    return load();
}

bool Localita::cacheAll() {
    locales.clear();
    return FileUtils::parseFiles(localesPath, locales);
}

void Localita::clearCache() {
    Localita::locales.clear();
}

bool Localita::loadFromCache(const std::string& localeCode) {
    if (locales.find(localeCode) != locales.end()) {
        return false;
    }

    currentLocale = localeCode;
    selectedLocale = locales[localeCode];

    return true;
}

bool Localita::loadFromCache() {
    return loadFromCache(currentLocale);
}

bool Localita::reloadFromCache(const std::string& localeCode) {
    selectedLocale.clear();
    return loadFromCache(localeCode);
}

bool Localita::reloadFromCache() {
    return reloadFromCache(Localita::currentLocale);
}

std::vector<std::string> Localita::listLocales(){

    return Localita::availableLocales;
}

std::string Localita::listLocalesString(){
    std::string locales;
    for (std::string locale : availableLocales) {
        locales += locale + " ";
    }

    return locales;
}

std::string Localita::getText(const std::string& textName) {
    auto it = selectedLocale.find(textName);
    if (it != selectedLocale.end()) {
        return it->second;
    }

    if (!fallbackLocale.empty() && locales.find(fallbackLocale) != locales.end()) {
        auto& fallbackMap = locales[fallbackLocale];
        auto fb = fallbackMap.find(textName);
        if (fb != fallbackMap.end()) {
            return fb->second;
        }
    }

    return "[[" + textName + "]]";
}

bool Localita::isLoaded() const {
    return !selectedLocale.empty();
}

bool Localita::isCached(const std::string& localeCode) const {
    return locales.find(localeCode) != locales.end();
}

bool Localita::hasText(const std::string& textKey) const {
    return selectedLocale.find(textKey) != selectedLocale.end();
}

std::vector<std::string> Localita::getAllKeys() const {
    std::vector<std::string> keys;
    for (const auto& pair : selectedLocale) {
        keys.push_back(pair.first);
    }
    return keys;
}

std::unordered_map<std::string, std::string> Localita::dumpCurrent() const {
    return selectedLocale;
}

