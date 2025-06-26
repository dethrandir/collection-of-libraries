// SecurityUtils.h - Utility functions for secure memory handling
// Provides helpers for securely erasing sensitive data from memory.

#pragma once

namespace SecurityUtils {
    // Securely erase the contents of a string from memory
    void secure_erase(std::string& str) noexcept;
}