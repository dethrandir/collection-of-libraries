// Charsets.h - Defines character sets used for password generation
// Contains constants for lowercase, uppercase, numbers, symbols, and default parser character.

#pragma once

// Character sets
namespace CharSets {
    // Lowercase alphabet
    static constexpr const char* lowercase = "abcdefghijklmnopqrstuvwxyz";
    // Uppercase alphabet
    static constexpr const char* uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    // Numeric digits
    static constexpr const char* numbers = "0123456789";
    // Common symbol characters
    static constexpr const char* symbols = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
}