//FileUtils.cpp

#include "../include/FileUtils.hpp"

#include <string>
#include <filesystem>
#include <vector>
#include <iostream>
#include <fstream>
#include <unordered_map>

#include "../include/StringUtils.hpp"
#include <algorithm>

namespace FileUtils 
{

bool checkDirectory(const std::filesystem::path& checkPath){
    return std::filesystem::exists(checkPath);
}

bool findTxtAndIniFiles(const std::filesystem::path& path, std::vector<std::filesystem::path>& files) {
    try{
        for(std::filesystem::directory_entry filepath : std::filesystem::directory_iterator(path)) {
            std::string ext = filepath.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if(filepath.is_regular_file() && (ext == ".txt" || ext == ".ini")) {
                files.push_back(filepath.path());
            }
        }
    }catch(...) {
        return false;
    }

    return true;
}

bool grepLocaleCodes(std::vector<std::filesystem::path>& files, std::vector<std::string>& localeCodes) {
    try {
        for (const std::filesystem::path& file : files) {
            localeCodes.push_back(file.stem().string());
        }
    } catch (...) {
        return false;
    }

    return true;
}

bool collectLines(const std::filesystem::path& path, std::vector<std::string>& lines) {
    try{
        std::string line;

        std::ifstream localeFile(path);
        while(std::getline(localeFile, line)) {
            lines.push_back(line);
        }
    }catch(...) {
        return false;
    }

    return true;
}

bool setCodes(const std::string& path, std::vector<std::string>& localeCodes){
    std::vector<std::filesystem::path> files;

    if(checkDirectory(path)){
        
        try {
            findTxtAndIniFiles(path, files);
            grepLocaleCodes(files, localeCodes);

        }catch(...) {
            return false;
        }
    } else {
        return false;
    }

    return true;
}

bool parseFile(const std::string& path, const std::string& localeCode, std::unordered_map<std::string, std::string>& selectedLocale) {
    std::filesystem::path fileIni = path + "/" + localeCode + ".ini";
    std::filesystem::path fileTxt = path + "/" + localeCode + ".txt";
    std::filesystem::path file;

    if (std::filesystem::exists(fileIni)) {
        file = fileIni;
    } else if (std::filesystem::exists(fileTxt)) {
        file = fileTxt;
    } else {
        std::cerr << "Locale file not found: " << fileIni << " or " << fileTxt << '\n';
        return false;
    }

    std::vector<std::string> lines;

    if (!FileUtils::collectLines(file, lines)) {
        std::cerr << "Failed to read lines from: " << file << '\n';
        return false;
    }

    StringUtils::parseLines(lines, selectedLocale);
    return true;
}


bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales) {

    std::vector<std::filesystem::path> files;
    std::vector<std::string> localeCodes;

    std::vector<std::string> lines;
    std::vector<std::pair<std::filesystem::path, std::vector<std::string>>> filesAndLines;


    std::unordered_map<std::string, std::string> textMap;
    

    if(checkDirectory(path)){
        findTxtAndIniFiles(path, files);
        grepLocaleCodes(files, localeCodes);
        
        for(size_t i = 0; i < files.size(); i++){
            lines.clear();
            collectLines(files[i], lines);
            filesAndLines.push_back({files[i], lines});
        }

        for(size_t i = 0; i < filesAndLines.size(); i++) {
            textMap.clear();
            StringUtils::parseLines(filesAndLines[i].second, textMap);
            locales[localeCodes[i]] = textMap;
        }


    }else{
        std::cerr << "Something gone wrong!" << std::endl;
        return false;
    }

    return true;
}

}