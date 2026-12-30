// Localita.hpp
#pragma once

#include <string>
#include <filesystem>
#include <vector>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <algorithm>

namespace StringUtils 
{
    
inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end = s.find_last_not_of(" \t\n\r");

    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

inline std::string stripQuotesIfWrapped(const std::string& s) {
    if (s.length() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.length() - 2);
    }
    return s;
}

inline void parseLine(const std::string& line, std::unordered_map<std::string, std::string>& locale) {
    const char COMMENT = '#';
    const char PARSER = '=';

    if (line.empty() || line[0] == COMMENT || line[0] == '[') return;

    size_t parserPos = line.find(PARSER);

    if (parserPos == std::string::npos) return;

    std::string textName = line.substr(0, parserPos);
    std::string textValue = line.substr(parserPos + 1);

   
    locale[trim(textName)] = stripQuotesIfWrapped(trim(textValue));
}

inline void parseLines(const std::vector<std::string>& lines, std::unordered_map<std::string, std::string>& locale){

    for(size_t i = 0; i < lines.size(); i++){
        parseLine(lines[i], locale);
    }
}

}

namespace FileUtils 
{

inline bool checkDirectory(const std::filesystem::path& checkPath){
    return std::filesystem::exists(checkPath);
}

inline bool findTxtAndIniFiles(const std::filesystem::path& path, std::vector<std::filesystem::path>& files) {
    try{
        for(std::filesystem::directory_entry filepath : std::filesystem::directory_iterator(path)) {
            std::string ext = filepath.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if(filepath.is_regular_file() && (ext == ".txt" || ext == ".ini")) {
                files.push_back(filepath.path());
            }
        }
    }catch(...) {
        return false;
    }

    return true;
}

inline bool grepLocaleCodes(std::vector<std::filesystem::path>& files, std::vector<std::string>& localeCodes) {
    try {
        for (const std::filesystem::path& file : files) {
            localeCodes.push_back(file.stem().string());
        }
    } catch (...) {
        return false;
    }

    return true;
}

inline bool collectLines(const std::filesystem::path& path, std::vector<std::string>& lines) {
    try{
        std::string line;

        std::ifstream localeFile(path);
        while(std::getline(localeFile, line)) {
            lines.push_back(line);
        }
    }catch(...) {
        return false;
    }

    return true;
}

inline bool setCodes(const std::string& path, std::vector<std::string>& localeCodes){
    std::vector<std::filesystem::path> files;

    if(checkDirectory(path)){
        
        try {
            findTxtAndIniFiles(path, files);
            grepLocaleCodes(files, localeCodes);

        }catch(...) {
            return false;
        }
    } else {
        return false;
    }

    return true;
}

inline bool parseFile(const std::string& path, const std::string& localeCode, std::unordered_map<std::string, std::string>& selectedLocale) {
    std::filesystem::path fileIni = path + "/" + localeCode + ".ini";
    std::filesystem::path fileTxt = path + "/" + localeCode + ".txt";
    std::filesystem::path file;

    if (std::filesystem::exists(fileIni)) {
        file = fileIni;
    } else if (std::filesystem::exists(fileTxt)) {
        file = fileTxt;
    } else {
        std::cerr << "Locale file not found: " << fileIni << " or " << fileTxt << '\n';
        return false;
    }

    std::vector<std::string> lines;

    if (!FileUtils::collectLines(file, lines)) {
        std::cerr << "Failed to read lines from: " << file << '\n';
        return false;
    }

    StringUtils::parseLines(lines, selectedLocale);
    return true;
}


inline bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales) {

    std::vector<std::filesystem::path> files;
    std::vector<std::string> localeCodes;

    std::vector<std::string> lines;
    std::vector<std::pair<std::filesystem::path, std::vector<std::string>>> filesAndLines;


    std::unordered_map<std::string, std::string> textMap;
    

    if(checkDirectory(path)){
        findTxtAndIniFiles(path, files);
        grepLocaleCodes(files, localeCodes);
        
        for(size_t i = 0; i < files.size(); i++){
            lines.clear();
            collectLines(files[i], lines);
            filesAndLines.push_back({files[i], lines});
        }

        for(size_t i = 0; i < filesAndLines.size(); i++) {
            textMap.clear();
            StringUtils::parseLines(filesAndLines[i].second, textMap);
            locales[localeCodes[i]] = textMap;
        }


    }else{
        std::cerr << "Something gone wrong!" << std::endl;
        return false;
    }

    return true;
}

}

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

inline bool Localita::init(){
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

inline void Localita::reset() {
    currentLocale.clear();
    selectedLocale.clear();
    availableLocales.clear();
    locales.clear();
}

inline void Localita::setLocalePath(const std::string& path){

    Localita::localesPath = path;
}

inline void Localita::setFallbackLocale(const std::string& localeCode){
    Localita::fallbackLocale = localeCode;
}

inline void Localita::setLocale(const std::string& localeCode){
    Localita::currentLocale = localeCode;
}

inline bool Localita::loadFallback(){
    return FileUtils::parseFile(Localita::localesPath, Localita::fallbackLocale, Localita::locales[fallbackLocale]);
}

inline bool Localita::load(const std::string& localeCode) {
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

    if (!fallbackLocale.empty() && locales.find(fallbackLocale) != locales.end()) {
        currentLocale = fallbackLocale;
        selectedLocale = locales[fallbackLocale];
        return true;
    }

    return false;
}

inline bool Localita::load() {
    if (currentLocale.empty()) {
        return false;
    }

    return load(Localita::currentLocale);
}

inline bool Localita::reload(const std::string& localeCode){
    Localita::selectedLocale.clear();

    return load(localeCode);
}

inline bool Localita::reload(){
    Localita::selectedLocale.clear();

    return load();
}

inline bool Localita::cacheAll() {
    locales.clear();
    return FileUtils::parseFiles(localesPath, locales);
}

inline void Localita::clearCache() {
    Localita::locales.clear();
}

inline bool Localita::loadFromCache(const std::string& localeCode) {
    if (locales.find(localeCode) != locales.end()) {
        return false;
    }

    currentLocale = localeCode;
    selectedLocale = locales[localeCode];

    return true;
}

inline bool Localita::loadFromCache() {
    return loadFromCache(currentLocale);
}

inline bool Localita::reloadFromCache(const std::string& localeCode) {
    selectedLocale.clear();
    return loadFromCache(localeCode);
}

inline bool Localita::reloadFromCache() {
    return reloadFromCache(Localita::currentLocale);
}

inline std::vector<std::string> Localita::listLocales(){

    return Localita::availableLocales;
}

inline std::string Localita::listLocalesString(){
    std::string locales;
    for (std::string locale : availableLocales) {
        locales += locale + " ";
    }

    return locales;
}

inline std::string Localita::getText(const std::string& textName) {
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

inline bool Localita::isLoaded() const {
    return !selectedLocale.empty();
}

inline bool Localita::isCached(const std::string& localeCode) const {
    return locales.find(localeCode) != locales.end();
}

inline bool Localita::hasText(const std::string& textKey) const {
    return selectedLocale.find(textKey) != selectedLocale.end();
}

inline std::vector<std::string> Localita::getAllKeys() const {
    std::vector<std::string> keys;
    for (const auto& pair : selectedLocale) {
        keys.push_back(pair.first);
    }
    return keys;
}

inline std::unordered_map<std::string, std::string> Localita::dumpCurrent() const {
    return selectedLocale;
}

