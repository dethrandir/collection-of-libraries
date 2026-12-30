#include <string>
#include <filesystem>
#include <fstream>
#include <vector>
#include <unordered_map>

#include <algorithm>
#include <cctype>

namespace ConfigUtils
{

    bool checkConfigFileExists(const std::string &path) {
        std::filesystem::path configPath(path);
        return std::filesystem::exists(configPath);
    }

    bool createConfigFile(const std::string& path) {
        std::filesystem::path configPath(path);
        if (!std::filesystem::exists(configPath)) {
            std::filesystem::create_directories(configPath.parent_path());
            std::ofstream configFile(configPath);
            if (configFile.is_open()) {
                configFile << "# Configuration file for Minifetcher\n";
                configFile << "osname=true\n";
                configFile << "kernel=true\n";
                configFile << "hostname=true\n";
                configFile << "uptime=true\n";
                configFile << "cpu=true\n";
                configFile << "gpu=true\n";
                configFile << "memory=true\n";
                configFile << "disk=true\n";
                configFile << "shell=true\n";
                configFile.close();
                return true;
            }
        }
        return false;
    }

    std::unordered_map<std::string, std::string> LoadConfig(const std::string& configFilePath) {
        std::unordered_map<std::string, std::string> configData;
        std::ifstream file(configFilePath);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open config file: " + configFilePath);
        }

        auto trim = [](std::string s) -> std::string {
            s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
                return !std::isspace(ch);
            }));
            s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
                return !std::isspace(ch);
            }).base(), s.end());
            return s;
        };
        
        std::string line;
        while (std::getline(file, line)) {
            // Trim whitespace from the line
            line = trim(line);

            //if starts with '#' or is empty, skip it
            if (line.empty() || line[0] == '#') {
                continue;
            }
            size_t delimiterPos = line.find('=');
            if (delimiterPos != std::string::npos) {
                std::string key = line.substr(0, delimiterPos);
                std::string value = line.substr(delimiterPos + 1);
                configData[trim(key)] = trim(value);
            }
        }
        file.close();
        return configData;
    }

    bool SaveConfig(const std::string& configFilePath, const std::unordered_map<std::string, std::string>& configData) {
        std::ofstream file(configFilePath);
        if (!file.is_open()) {
            return false;
        }
        
        for (const auto& pair : configData) {
            file << pair.first << "=" << pair.second << "\n";
        }
        file.close();
        return true;
    }

    std::vector<std::string> GetConfigKeys(const std::unordered_map<std::string, std::string>& configData) {
        std::vector<std::string> keys;
        for (const auto& pair : configData) {
            keys.push_back(pair.first);
        }
        return keys;
    }

    std::string GetConfigValue(const std::unordered_map<std::string, std::string>& configData, const std::string& key) {
        auto it = configData.find(key);
        if (it != configData.end()) {
            return it->second;
        }
        return "";
    }
}