#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

namespace FileUtils
{
    bool FileExists(const std::string& filePath);

    std::string ReadFile(const std::string& filePath);

    void WriteFile(const std::string& filePath, const std::string& content);
    
} // namespace FileUtils