#include "../include/ConfigUtils.hpp"
#include "../include/CommandUtils.hpp"
#include <iostream>

#include "../include/FetchUtils.hpp"

#include <unordered_map>
#include <string>
#include <vector>

#include <cstdlib>
#include <string>
#include <iostream>

int main() {

    std::vector<std::string> output;

    std::string homeDir = std::getenv("HOME");
    std::string configFilePath = homeDir + "/.config/minifetcher/config.cfg";

    if(!ConfigUtils::checkConfigFileExists(configFilePath)) {
        if(!ConfigUtils::createConfigFile(configFilePath)) {
            std::cerr << "Error creating config file at: " << configFilePath << std::endl;
            return 1;
        }
    }

    auto configData = ConfigUtils::LoadConfig(configFilePath);
    if(configData["osname"] == "true") {
        std::string osName = FetchUtils::GetOsInfo("pretty_name");
        output.push_back("OS: " + osName);
    }

    if(configData["kernel"] == "true") {
        std::string kernelVersion = FetchUtils::GetKernelVersion();
        output.push_back("Kernel: " + kernelVersion);
    }
    
    if(configData["hostname"] == "true") {
        std::string hostname = FetchUtils::GetHostname();
        output.push_back("Hostname: " + hostname);
    }
    if(configData["uptime"] == "true") {
        std::string uptime = FetchUtils::GetUptime();
        output.push_back("Uptime: " + uptime);
    }
    if(configData["cpu"] == "true") {
        std::string cpuInfo = FetchUtils::GetCpuInfo();
        output.push_back(cpuInfo);
    }
    if(configData["gpu"] == "true") {
        std::string gpuInfo = FetchUtils::GetGpuInfo();
        output.push_back(gpuInfo);
    }
    if(configData["memory"] == "true") {
        std::string memoryInfo = FetchUtils::GetMemoryInfo();
        output.push_back("Memory Info: " + memoryInfo);
    }
    if(configData["disk"] == "true") {
        std::string diskInfo = FetchUtils::GetDiskInfo();
        output.push_back("Disk Info: " + diskInfo);
    }
    if (configData["shell"] == "true") {
        std::string shellInfo = FetchUtils::GetShellInfo();
        output.push_back(shellInfo);
    
    }


    for (const auto& line : output) {
        std::cout << line << std::endl;
    }
    return 0;
}