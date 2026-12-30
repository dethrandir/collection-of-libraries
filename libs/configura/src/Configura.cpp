//Configura.cpp

#include <string>
#include <unordered_map>
#include <iostream>

#include "../include/FileUtils.hpp"
#include "../include/Configura.hpp"


void Configura::setConfigFilePath(const std::string& filePath) {
    this->configFilePath = filePath;
}
std::string Configura::getConfigFilePath() const {
    return this->configFilePath;
}

std::unordered_map<std::string, std::unordered_map<std::string, std::string>> Configura::readConfig() {
    if (!FileUtils::checkFile(this->configFilePath)) {
        std::cerr << "Something went wrong while reading config file." << std::endl;
        return {};
    }
    std::vector<std::string> lines = FileUtils::readFile(this->configFilePath);
    std::unordered_map<std::string, std::vector<std::string>> parsedSections = FileUtils::parseSections(lines);
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> config = FileUtils::parseLines(parsedSections);

    return config;
}

bool Configura::writeConfig(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config, bool backupBeforeWrite) {
    try {
        if (FileUtils::checkFile(this->configFilePath)) {
            if (backupBeforeWrite) {
                FileUtils::saveBackup(this->configFilePath);
            }
        } else {
            FileUtils::createFile(this->configFilePath);
        }
        FileUtils::writeConfigFile(config, this->configFilePath);
        return true;
    } catch (...) {
        return false;
    }
}

bool Configura::saveBackup() {
    return FileUtils::saveBackup(this->configFilePath);
}