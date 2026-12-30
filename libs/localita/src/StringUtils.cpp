//StringUtils.cpp, by Bekir Efe Öztürk


#include <algorithm>
#include <string>
#include "../include/StringUtils.hpp"
#include <unordered_map>
#include <vector>

namespace StringUtils 
{
    
std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end = s.find_last_not_of(" \t\n\r");

    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

std::string stripQuotesIfWrapped(const std::string& s) {
    if (s.length() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.length() - 2);
    }
    return s;
}

void parseLine(const std::string& line, std::unordered_map<std::string, std::string>& locale) {
    const char COMMENT = '#';
    const char PARSER = '=';

    if (line.empty() || line[0] == COMMENT || line[0] == '[') return;

    size_t parserPos = line.find(PARSER);

    if (parserPos == std::string::npos) return;

    std::string textName = line.substr(0, parserPos);
    std::string textValue = line.substr(parserPos + 1);

   
    locale[trim(textName)] = stripQuotesIfWrapped(trim(textValue));
}

void parseLines(const std::vector<std::string>& lines, std::unordered_map<std::string, std::string>& locale){

    for(size_t i = 0; i < lines.size(); i++){
        parseLine(lines[i], locale);
    }
}

}