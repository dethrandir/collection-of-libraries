#include "../include/FetchUtils.hpp"
#include "../include/CommandUtils.hpp"
#include "../include/FileUtils.hpp"
#include <string>

#include <vector>

namespace FetchUtils 
{
    std::string GetOsInfo(std::string infoType) {
        std::string osfile = "/etc/os-release";
        if (FileUtils::FileExists(osfile)) {
            std::string content = FileUtils::ReadFile(osfile);
            std::string osName;
            std::string version;
            std::string id;

            std::istringstream stream(content);
            std::string line;
            while (std::getline(stream, line)) {
                if (line.find("PRETTY_NAME=") == 0) {
                    osName = line.substr(line.find('=') + 1);
                    if (osName.front() == '"' && osName.back() == '"') {
                        osName = osName.substr(1, osName.size() - 2); // remove quotes
                    }
                } else if (line.find("VERSION=") == 0) {
                    version = line.substr(line.find('=') + 1);
                    if (version.front() == '"' && version.back() == '"') {
                        version = version.substr(1, version.size() - 2); // remove quotes
                    }
                } else if (line.find("ID=") == 0) {
                    id = line.substr(line.find('=') + 1);
                    if (id.front() == '"' && id.back() == '"') {
                        id = id.substr(1, id.size() - 2); // remove quotes
                    }
                }
            }


            if (infoType == "pretty_name") {
                return osName.empty() ? "Unknown OS" : osName;
            } else if (infoType == "version") {
                return version.empty() ? "Unknown Version" : version;
            } else if (infoType == "id") {
                return id.empty() ? "Unknown ID" : id;
            } else {
                return "Invalid info type requested!";
            }
            
        }
        return "Something went wrong while fetching OS info!";
    }

    std::string GetKernelVersion() {
        return CommandUtils::ExecCommand("uname -r");
    }

    std::string GetHostname() {
        return CommandUtils::ExecCommand("hostname");
    }

    std::string GetUptime() {
        return CommandUtils::ExecCommand("uptime -p");
    }

    std::string GetCpuInfo() {
        std::string cpuInfoFile = "/proc/cpuinfo";
        if (FileUtils::FileExists(cpuInfoFile)) {
            std::string content = FileUtils::ReadFile(cpuInfoFile);
            std::istringstream stream(content);
            std::string line;
            std::string cpuModel;
            while (std::getline(stream, line)) {
                if (line.find("model name") != std::string::npos) {
                    cpuModel = line.substr(line.find(':') + 2); // +2 to skip ": "
                    break;
                }
            }
            return cpuModel.empty() ? "Unknown CPU" : "CPU: " + cpuModel;
        }
        return "Could not fetch CPU info!";
    }

    std::string GetGpuInfo() {
        std::string gpuInfo = CommandUtils::ExecCommand("lspci | grep -i vga");
        if (gpuInfo.empty()) {
            return "No GPU found!";
        }
    
        std::istringstream stream(gpuInfo);
        std::string line;
        std::vector<std::string> gpuNames;
    
        while (std::getline(stream, line)) {
            if (line.find("VGA compatible controller") != std::string::npos) {
                // Find the start of the GPU name
                size_t startPos = line.find(':') + 2; // +2 to skip ": "
                //but there is another : set the second : to startpos.
                //example: 01:00.0 VGA compatible controller: NVIDIA Corporation GP107 [GeForce GTX 1050 Ti] (rev a1)
                startPos = line.find(':', startPos) + 2; // Find the second ':' to skip it as well
                if (startPos == std::string::npos) {
                    continue; // If no second ':' found, skip this line
                }
                size_t endPos = line.find('(', startPos); // Find '(' to exclude extra info
                if (endPos != std::string::npos) {
                    gpuNames.push_back(line.substr(startPos, endPos - startPos));
                } else {
                    gpuNames.push_back(line.substr(startPos)); // If no '(' exists, take the rest
                }
            }
        }
    
        if (gpuNames.empty()) {
            return "No GPU found!";
        }
    
        // Combine GPU names into a single string
        std::string result;
        for (const auto& name : gpuNames) {
            result += "GPU: " + name + "\n";
        }
    
        return result;
    }

    std::string GetMemoryInfo() {
        std::string memInfoFile = "/proc/meminfo";
        if (FileUtils::FileExists(memInfoFile)) {
            std::string content = FileUtils::ReadFile(memInfoFile);
            std::istringstream stream(content);
            std::string line;
            std::string totalMem;
            while (std::getline(stream, line)) {
                if (line.find("MemTotal:") != std::string::npos) {
                    totalMem = line.substr(line.find(':') + 1);
                    break;
                }
            }
            //return totalMem.empty() ? "Unknown Memory" : totalMem;
            //return kb to mb
            if (!totalMem.empty()) {
                size_t pos = totalMem.find("kB");
                if (pos != std::string::npos) {
                    totalMem = totalMem.substr(0, pos);
                    long long memKb = std::stoll(totalMem);
                    double memMb = static_cast<double>(memKb) / 1024.0;
                    return std::to_string(static_cast<int>(memMb)) + " MB";
                }
            }
            return "Unknown Memory";
        }
        return "Could not fetch Memory info!";
    }

    std::string GetDiskInfo() {
        std::string diskInfo = CommandUtils::ExecCommand("df -h --total | grep total");
        if (diskInfo.empty()) {
            return "No Disk found!";
        }

        //split by spaces and get the second element
        std::istringstream stream(diskInfo);
        std::string token;
        std::vector<std::string> tokens;
        while (stream >> token) {
            tokens.push_back(token);
        }
        if (tokens.size() > 1) {
            return tokens[1]; 
        }
        return "Could not fetch Disk info!";
    }

    std::string GetShellInfo() {
        std::string shell = CommandUtils::ExecCommand("echo $SHELL");
        if (shell.empty()) {
            return "No Shell found!";
        }
        //remove the path and get only the name
        size_t pos = shell.find_last_of('/');
        if (pos != std::string::npos) {
            shell = shell.substr(pos + 1);
        }
        return "Shell: " + shell;
    }
}