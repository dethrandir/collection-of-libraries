// tests/test_fileutils.cpp

#include <iostream>
#include <unordered_map>
#include <string>

#include "../include/FileUtils.hpp"

int main() {
    std::string path = "../locales";  // senin locale dosyalarını koyduğun klasör

    // locales -> { dosya_adı : { anahtar : değer } }
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> locales;

    if (!FileUtils::parseFiles(path, locales)) {
        std::cerr << "parseFiles başarısız oldu!" << std::endl;
        return 1;
    }

    std::cout << "✅ parseFiles başarılı!\n" << std::endl;

    for (const auto& [filename, translations] : locales) {
        std::cout << "[" << filename << "]" << std::endl;
        for (const auto& [key, value] : translations) {
            std::cout << "  " << key << " = " << value << std::endl;
        }
        std::cout << std::endl;
    }

    return 0;
}
