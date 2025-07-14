//FileUtils.cpp

#include <cstdio>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <filesystem>
#include <iostream>

#include "../include/FileUtils.hpp"
#include "../include/StringUtils.hpp"

namespace FileUtils
{

    bool checkFile(const std::string& filePath) {
        if(!std::filesystem::exists(filePath)) {
            return false;
        }
        return true;
    }

    bool createFile(const std::string& filePath) {
        std::ofstream file(filePath);
        if (!file.is_open()) {
            std::cerr << "Error: Unable to create file " << filePath << "\n";
            return false;
        }
        return true;
    }

    bool saveBackup(const std::string& filePath) {
        namespace fs = std::filesystem;

        fs::path original(filePath);
        fs::path backup = original;
        backup += ".bak";

        try {
            if (!fs::exists(original)) {
                std::cerr << "Error: Original file does not exist: " << filePath << "\n";
                return false;
            }

            fs::copy_file(original, backup, fs::copy_options::overwrite_existing);
        } catch (const fs::filesystem_error& e) {
            std::cerr << "Filesystem error during backup: " << e.what() << "\n";
            return false;
        }

        return true;
    }


    bool writeConfigFile(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config, const std::string& filePath) {
        std::ofstream file(filePath);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot open file for writing: " << filePath << "\n";
            return false;
        }

        for(const auto& section : config) {
            std::string sectionTitle = "[" + section.first + "]";
            file << sectionTitle << "\n";
            for(const auto& item : section.second) {
                file << item.first + " = " << item.second << "\n";
            }
            file << "\n";
        }
        return true;
    }

    std::vector<std::string> readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        std::vector<std::string> lines;
        std::string line;

        while(getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
        return lines;
    }

    std::unordered_map<std::string, std::vector<std::string>> parseSections(const std::vector<std::string>& lines) {
        std::unordered_map<std::string, std::vector<std::string>> parsedSections;
        std::unordered_map<std::string, std::pair<int, int>> sectionPositions; //section name, startline, endline.
        for (size_t i = 0; i < lines.size(); i++) {
            std::string line = lines[i];
            std::string trimmedLine = StringUtils::trim(line);
            int endPos;
            int startLine;
            int endLine = lines.size(); //default
            bool sectionFound = false;
            bool endLineFound = false;
            
            std::string sectionName;
            if(trimmedLine.empty() || trimmedLine[0] == '#')
                continue;
            if(trimmedLine[0] == '[') { //new section
                for (size_t j = 1; j < trimmedLine.size(); j++) {
                    if(trimmedLine[j] == ']'){
                        endPos = j;
                        break;
                    }
                }
                std::string foundSection = trimmedLine.substr(1, endPos -1);
                if(sectionFound == false) {
                    sectionName = foundSection;
                    startLine = i;
                }
                if(sectionFound == true && foundSection == sectionName) { //endline found
                    endLine = i;
                    endLineFound = true;
                }
                sectionFound = true;
                if(sectionFound == true && endLineFound == true) {
                    sectionPositions[sectionName] = std::pair{startLine, endLine};
                    sectionFound = false;
                    endLineFound = false;
                    
                }
            }
        }

        //push lines
        for (const auto& [sectionName, pos] : sectionPositions) {
            std::vector<std::string> sectionLines;
            for (int i = pos.first + 1; i < pos.second; i++) {
                sectionLines.push_back(StringUtils::trim(lines[i]));
            }
            parsedSections[sectionName] = sectionLines;
        }

            return parsedSections;
        }

        std::unordered_map<std::string, std::unordered_map<std::string, std::string>> parseLines(const std::unordered_map<std::string, std::vector<std::string>>& parsedSections) {
            std::unordered_map<std::string, std::unordered_map<std::string, std::string>> config;

            for (const auto& parsedSection : parsedSections) {
                std::unordered_map<std::string, std::string> parsedLines;
                for( auto line : parsedSection.second ) {
                    StringUtils::parseLine(line, parsedLines);
                }
                config[parsedSection.first] = parsedLines;
            }

            return config;
        }

}