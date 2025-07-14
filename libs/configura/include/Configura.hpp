//Configura.hpp

#pragma once

#include <string>
#include <unordered_map>

class Configura {

public:
    void setConfigFilePath(const std::string& filePath);
    std::string getConfigFilePath() const;

    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> readConfig();

    bool writeConfig(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config, bool backupBeforeWrite=true);

    bool saveBackup();

private:
    std::string configFilePath;
};