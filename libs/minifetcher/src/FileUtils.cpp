#include <string>
#include <fstream>
#include <filesystem>

namespace FileUtils
{
    bool FileExists(const std::string& filePath) {
        return std::filesystem::exists(filePath);
    }

    std::string ReadFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filePath);
        }
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        return content;
    }

    void WriteFile(const std::string& filePath, const std::string& content) {
        std::ofstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file for writing: " + filePath);
        }
        file << content;
        file.close();
    }
} // namespace FileUtils