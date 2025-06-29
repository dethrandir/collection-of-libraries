//FileUtils.cpp

#include "../include/FileUtils.hpp"

#include <string>
#include <filesystem>
#include <vector>
#include <iostream>
#include <fstream>
#include <unordered_map>

#include "../include/StringUtils.hpp"

namespace FileUtils 
{

bool checkDirectory(std::filesystem::path checkPath){
    return std::filesystem::exists(checkPath);
}

bool findTxtFiles(const std::filesystem::path& path, std::vector<std::filesystem::path>& files) {
    try{
        for(std::filesystem::directory_entry filepath : std::filesystem::directory_iterator(path)) {
            if(filepath.is_regular_file() && filepath.path().extension() == ".txt") {
                files.push_back(filepath.path());
            }
        }
    }catch(...) {
        return false;
    }

    return true;
}

bool grepFileNames(std::vector<std::filesystem::path>& files, std::vector<std::string>& fileNames) {
    try {
        for (const std::filesystem::path& file : files) {
            fileNames.push_back(file.stem().string());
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


bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales) {

    std::vector<std::filesystem::path> files;
    std::vector<std::string> fileNames;

    std::vector<std::string> lines;
    std::vector<std::pair<std::filesystem::path, std::vector<std::string>>> filesAndLines;


    std::unordered_map<std::string, std::string> textMap;
    

    if(checkDirectory(path)){
        findTxtFiles(path, files);
        grepFileNames(files, fileNames);
        
        for(size_t i = 0; i < files.size(); i++){
            lines.clear();
            collectLines(files[i], lines);
            filesAndLines.push_back({files[i], lines});
        }

        for(size_t i = 0; i < filesAndLines.size(); i++) {
            textMap.clear();
            StringUtils::parseLines(filesAndLines[i].second, textMap);
            locales[fileNames[i]] = textMap;
        }


    }else{
        std::cerr << "Something gone wrong!" << std::endl;
        return false;
    }

    return true;
}

}