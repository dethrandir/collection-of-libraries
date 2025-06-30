#pragma once

#include <string>
#include <unordered_map>

#include <filesystem>
#include <vector>

namespace FileUtils 
{

    bool checkDirectory(const std::filesystem::path& checkPath);
    
    bool findTxtAndIniFiles(const std::filesystem::path& path, std::vector<std::filesystem::path>& files);
    
    bool grepLocaleCodes(std::vector<std::filesystem::path>& files, std::vector<std::string>& fileNames);
    
    bool collectLines(const std::filesystem::path& path, std::vector<std::string>& lines);

    bool setCodes(const std::string& path, std::vector<std::string>& localeCodes);
 
    bool parseFile(const std::string& path, const std::string& localeCode, std::unordered_map<std::string, std::string>& selectedLocale);
    
    bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales);
    
}