#include <iostream>
#include <unordered_map>
#include "../include/Configura.hpp"

void printConfig(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config) {
    for (const auto& [section, kv] : config) {
        std::cout << "[" << section << "]\n";
        for (const auto& [key, value] : kv) {
            std::cout << key << " = " << value << "\n";
        }
        std::cout << "\n";
    }
}

int main() {
    Configura config;

    std::string path = "test_config.ini";
    config.setConfigFilePath(path);

    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> data = {
        {"General", {{"username", "dethrandir23"}, {"theme", "dark"}}},
        {"Limits", {{"max_tasks", "50"}, {"timeout", "120"}}}
    };

    std::cout << "Saving backup... ";
    if (config.saveBackup()) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAILED (may be first run)\n";
    }

    std::cout << "Writing config... ";
    if (config.writeConfig(data)) {
        std::cout << "OK\n";
    } else {
        std::cerr << "FAILED\n";
        return 1;
    }

    std::cout << "\nReading config from file...\n";
    auto readData = config.readConfig();

    printConfig(readData);

    return 0;
}
