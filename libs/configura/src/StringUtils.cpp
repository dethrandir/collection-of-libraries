//StringUtils.cpp
#include <cstddef>
#include <string>
#include <cctype>
#include <unordered_map>

namespace StringUtils
{
    std::string trim(const std::string& str) {
        size_t start = 0;
        while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) {
            ++start;
        }

        size_t end = str.size();
        while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
            --end;
        }

        return str.substr(start, end - start);
    }

    void parseLine(const std::string& line, std::unordered_map<std::string, std::string>& config) {
        int parserPoint = 0;
        for(size_t i = 0; i < line.size(); i++) {
            if(line[i] == '=' || line[i] == ':') {
                parserPoint = i;
            }
        }
        std::string key = trim(line.substr(0, parserPoint));
        std::string value = trim(line.substr(parserPoint +1));

        config[key] = value;
    }
}//namespace StringUtils