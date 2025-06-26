/*
    Kripton API

    Kripton is a C++ library that provides tools and utilities for password management,
    including password generation, entropy calculation, and character set selection.
    It helps users create secure passwords and manage password-related tasks efficiently.

    The library also provides secure memory handling features, such as safe allocation and deallocation,
    as well as utilities for cryptographic operations.

    Kripton uses libsodium for cryptographic functions, ensuring strong and reliable password generation and entropy calculations.
    It is designed to be easy to integrate into C++ projects and provides a comprehensive set of features for password security.
    [libsodium] https://libsodium.gitbook.io/doc/

    Note: This project is a library, not a standalone application.
    For a command-line interface, please check the Kripton CLI project:
    [kripton-cli] https://github.com/dethrandir23/kripton-cli

    This library is licensed under the MIT License.
    [MIT License] https://mit-license.org/
*/

#pragma once

#include <string>



class KriptonCore {

public:
    // Function to generate a secure password
    static std::string generatePassword(size_t length, const std::string& charset);

    // Function to calculate entropy of a password
    static double calculateEntropy(const std::string& password);

    static int calculateEntropySecurityLevel(const std::string& password);

    // Function to validate a password against a set of rules
    static bool validatePassword(const std::string& password);

    // Function to securely deallocate memory
    static void secureFree(void* ptr);

};