#pragma once

#include "../include/CommandUtils.hpp"
#include "../include/FileUtils.hpp"
#include <string>

namespace FetchUtils
{
    std::string GetOsInfo(std::string infoType="pretty_name");

    std::string GetKernelVersion();

    std::string GetHostname();

    std::string GetUptime();

    std::string GetCpuInfo();

    std::string GetGpuInfo();
    
    std::string GetMemoryInfo();

    std::string GetDiskInfo();

    std::string GetShellInfo();
} // namespace FetchUtils