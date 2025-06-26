#include "../include/KriptonCore.hpp"
#include <sodium.h>
#include <stdexcept>
#include "../include/Charsets.hpp"
#include "../include/PasswordUtils.hpp"
#include "../include/SecurityUtils.hpp"
#include "../include/EntropyUtils.hpp"

namespace KriptonCore {


std::string KriptonCore::generatePassword(size_t length, const std::string& charset) {
    if (length == 0 || charset.empty()) {
        throw std::invalid_argument("Length must be greater than 0 and charset must not be empty.");
    }

    Preferences preferences;
    preferences.passwordLength = length;
    preferences.enableLowercase = charset.find(CharSets::lowercase) != std::string::npos;
    preferences.enableUppercase = charset.find(CharSets::uppercase) != std::string::npos;
    preferences.enableNumbers = charset.find(CharSets::numbers) != std::string::npos;
    preferences.enableSymbols = charset.find(CharSets::symbols) != std::string::npos;

    return PasswordUtils::generatePassword(preferences);
}

std::string KriptonCore::generatePassword(Preferences& preferences) {
    
    return PasswordUtils::generatePassword(preferences);
}

std::string KriptonCore::generateRawString(size_t length) {
    
    return PasswordUtils::generateRawString(length);
}


double KriptonCore::calculateEntropy(const std::string& password) {
    return EntropyUtils::calculateEntropy(password);

}

int KriptonCore::calculateEntropySecurityLevel(const double entropy) {
    return EntropyUtils::entropyLevel(entropy);
}

int KriptonCore::calculateEntropySecurityLevel(const std::string& password) {
    double entropy = EntropyUtils::calculateEntropy(password);
    return EntropyUtils::entropyLevel(entropy);

}

void KriptonCore::secureErase(std::string& str) {
    SecurityUtils::secure_erase(str);
    str.clear(); // Clear the string after secure erase
}

}