// src/PasswordUtils.cpp
#include "PasswordUtils.h"
#include <sodium.h>
#include <cmath>
#include <algorithm>
#include <vector>
#include <iostream>
#include "Texts.h"
#include <cstring>
#include <cmath>
#include <sstream>
#include "Constants.h"
#include <array>
#include <vector>
#include "Charsets.h"
#include "Output.h"

namespace PasswordUtils {

    //custom sodium urbg
    struct SodiumURBG {
            using result_type = uint32_t;
            static constexpr result_type min() { return 0; }
            static constexpr result_type max() { return UINT32_MAX; }

            result_type operator()() const {
                uint32_t num;
                randombytes_buf(&num, sizeof(num));
                return num;
            }
    };

    std::string createSelectedCharsets(const Types::Preferences& preferences) {
        //spaces for generation
        std::string usedCharacters = "";

        //add selected character sets.
        if (preferences.enableLowercase) usedCharacters += CharSets::lowercase;
        if (preferences.enableUppercase) usedCharacters += CharSets::uppercase;
        if (preferences.enableNumbers) usedCharacters += CharSets::numbers;
        if (preferences.enableSymbols) usedCharacters += CharSets::symbols;

        //prohibit it if no character set selected.
        if (usedCharacters.empty()) {
            Output::printLog(Types::LogType::Error, Texts::Error::TEXT_NO_CHARACTER_TYPES_SELECTED_ERROR, true);
            // Return an empty string to indicate no characters were selected
            return "";
        }

        return usedCharacters;
    }

    int selectPartCount(int length){
        // Use constants from Limits
        int partCount = std::max(int(ceil(double(length) / Constants::DEFAULT_PART_COUNT)), Constants::MIN_PART_COUNT);
        return partCount;
    }

    std::vector<std::string> createSubPasswords(int length, int partCount, const std::string& usedCharacters) {
        std::vector<std::string> subPasswords;

        for (int i = 0; i < partCount; ++i) {
            std::string subPassword;

            for (int j = 0; j < length; ++j) {
                subPassword += usedCharacters[randombytes_uniform(usedCharacters.length())];
            }

            subPasswords.push_back(subPassword);
        }

        return subPasswords;
    }


    std::vector<int> randomizeSubPasswordPartsLengths(int length, int partCount) {
        std::vector<int> randomLengths(partCount);
        int remainingLength = length - partCount * Constants::MIN_PER_PART; // Subtract min per part

        for(int i = 0; i < partCount -1; i++) {
            randomLengths[i] = randombytes_uniform(remainingLength + 1);
            remainingLength -= randomLengths[i];
        }

        randomLengths[partCount -1] = remainingLength; // Add the last part to fill the remaining length

        for(int i = 0; i < partCount; i++){
            randomLengths[i] += Constants::MIN_PER_PART; // Ensure each part has at least min per part
        }

        return randomLengths;
    }

    std::string randomlyCutStringToLength(const std::string& str, int length){

        if (length > str.length()) return str; // If length is greater than string length, return the whole string

        std::string result;

        for(int i = 0; i < length; ++i) {
            int randomIndex = randombytes_uniform(str.length());
            result += str[randomIndex];
        }
        return result;
    }


    std::vector<std::string> cutSubPasswordsToSubLengths(const std::vector<std::string>& subPasswords, const std::vector<int>& lengths) {
        std::vector<std::string> finalSubPasswords;

        for (size_t i = 0; i < subPasswords.size(); ++i) {
            if (lengths[i] > subPasswords[i].length()) {
                finalSubPasswords.push_back(subPasswords[i]); // If length is greater than string length, return the whole string
            } else {
                finalSubPasswords.push_back(randomlyCutStringToLength(subPasswords[i], lengths[i]));
            }
        }

        return finalSubPasswords;
    }

    std::string mergeSubPasswords(const std::vector<std::string>& subPasswords) {
        std::string mergedPassword;

        for (const auto& subPassword : subPasswords) {
            mergedPassword += subPassword;
        }

        return mergedPassword;
    }

    std::string shufflePassword(const std::string& password) {
        SodiumURBG rng;
        std::string shuffledPassword = password;
        std::shuffle(shuffledPassword.begin(), shuffledPassword.end(), rng);
        return shuffledPassword;
    }

    std::string hyperShufflePassword(const std::string& password, int length = Constants::HYPER_SHUFFLE_ITER) {
        SodiumURBG rng;
        std::string shuffledPassword = password;

        // Shuffle the password multiple times for better randomness
        for (int i = 0; i < length; ++i) {
            shuffledPassword = shufflePassword(shuffledPassword);
        }

        return shuffledPassword;
    }

    void enforceCharacterSets(std::string& password, const Types::Preferences& preferences) {
            std::vector<int> positions;
            for (int i = 0; i < password.length(); ++i) positions.push_back(i);

            SodiumURBG rng;

            // Karakter seti garantisi için pozisyonlar arasından rastgele seçim yapacağız
            auto getRandomPosition = [&]() -> int {
                std::uniform_int_distribution<> dist(0, positions.size() - 1);
                int idx = dist(rng);
                int pos = positions[idx];
                positions.erase(positions.begin() + idx);
                return pos;
            };

            auto ensureCharSet = [&](const std::string& charset) {
                if (password.find_first_of(charset) == std::string::npos) {
                    int pos = getRandomPosition();
                    password[pos] = charset[randombytes_uniform(charset.length())];
                }
            };

            if (preferences.enableLowercase) ensureCharSet(CharSets::lowercase);
            if (preferences.enableUppercase) ensureCharSet(CharSets::uppercase);
            if (preferences.enableNumbers) ensureCharSet(CharSets::numbers);
            if (preferences.enableSymbols) ensureCharSet(CharSets::symbols);
    }

    std::string randomPasswordGenerator(int length, const std::string& usedCharacters) {

        int partCount = selectPartCount(length);
        std::vector<std::string> subPasswords = createSubPasswords(length, partCount, usedCharacters);
        std::vector<int> subLengths = randomizeSubPasswordPartsLengths(length, partCount);
        std::vector<std::string> finalSubPasswords = cutSubPasswordsToSubLengths(subPasswords, subLengths);

        // Merge the final sub-passwords into a single password
        std::string mergedPassword = mergeSubPasswords(finalSubPasswords);

        // Shuffle the merged password for added security
        std::string shuffledPassword = shufflePassword(mergedPassword);

        return shuffledPassword;
    }

    std::string generatePassword(int length, const Types::Preferences& preferences) {
        // Create the selected character sets based on user preferences
        std::string usedCharacters = createSelectedCharsets(preferences);
        
        // If no character set is selected, return an empty string
        if (usedCharacters.empty()) {
            return "";
        }

        // Generate the password using the selected character sets
        std::string generatedPassword = randomPasswordGenerator(length, usedCharacters);
        // If enforcing selected character sets, ensure at least one character from each set is included
        if (preferences.enforceSelectedCharsets) {
            enforceCharacterSets(generatedPassword, preferences);
        }

        // Shuffle the final password for additional randomness
        std::string finalPassword = hyperShufflePassword(generatedPassword);

        return finalPassword;
    }


    //password entropy calculator
    double calculateEntropy(std::string& password){

        //predefine
        auto ensureCharSet = [&](const std::string& charset) {
            return password.find_first_of(charset) != std::string::npos;
        };
        
        //calculate range
        int range = 0;
        if(ensureCharSet(CharSets::lowercase)) range += strlen(CharSets::lowercase);
        if(ensureCharSet(CharSets::uppercase)) range += strlen(CharSets::uppercase);
        if(ensureCharSet(CharSets::numbers)) range += strlen(CharSets::numbers);
        if(ensureCharSet(CharSets::symbols)) range += strlen(CharSets::symbols);

        if (range == 0) return 0.0;

        //calculate entropy and return
        return password.length() * std::log2(range);
    }

    std::string entropyLevel(const double entropy) {
        if (entropy < Constants::veryLowEntropyUpLevel) return Texts::EntropyLevel::TEXT_VERY_LOW;
        else if (entropy < Constants::lowEntropyUpLevel) return Texts::EntropyLevel::TEXT_LOW;
        else if (entropy < Constants::mediumEntropyUpLevel) return Texts::EntropyLevel::TEXT_MEDIUM;
        else if (entropy < Constants::highEntropyUpLevel) return Texts::EntropyLevel::TEXT_HIGH;
        else return Texts::EntropyLevel::TEXT_VERY_HIGH;
    }

}