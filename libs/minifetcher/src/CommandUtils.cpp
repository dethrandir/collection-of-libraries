#include <string>

#include "../include/CommandUtils.hpp"

namespace CommandUtils 
{
    std::string ExecCommand(const std::string& command) {
        char buffer[128];
        std::string result = "";
        FILE* pipe = popen(command.c_str(), "r");
        if (!pipe) {
            return "popen() failed!";
        }
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            result += buffer;
        }
        pclose(pipe);
        return result;
    }
}