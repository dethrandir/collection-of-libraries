// include/PasswordUtils.h
#pragma once

#include <string>
#include "Types.h"
#include "Charsets.h"
#include <vector>

namespace PasswordUtils {

    std::string createSelectedCharsets(const Types::Preferences& preferences);
    int selectPartCount(int length);
    std::vector<std::string> createSubPasswords(int length, int partCount, const std::string& usedCharacters);
    std::vector<int> randomizeSubPasswordPartsLengths(int length, int partCount);
    std::string randomlyCutStringToLength(const std::string& str, int length);
    std::vector<std::string> cutSubPasswordsToSubLengths(const std::vector<std::string>& subPasswords, const std::vector<int>& lengths);
    std::string mergeSubPasswords(const std::vector<std::string>& subPasswords);
    std::string shufflePassword(const std::string& password);
    std::string hyperShufflePassword(const std::string& password, int length);
    void enforceCharacterSets(std::string& password, const Types::Preferences& preferences);
    std::string randomPasswordGenerator(int length, const std::string& usedCharacters);
    std::string generatePassword(int length, const Types::Preferences& preferences);
    double calculateEntropy(std::string& password);
    std::string entropyLevel(const double entropy);
}
