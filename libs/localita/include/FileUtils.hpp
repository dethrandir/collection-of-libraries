#pragma once

#include <string>
#include <unordered_map>

namespace FileUtils 
{

    bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales);
    
}