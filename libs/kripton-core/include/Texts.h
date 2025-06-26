// Texts.h - Contains all user-facing text constants for errors, usage, examples, and parameters
// Centralizes all messages and labels used throughout the CLI for easy localization and maintenance.

#pragma once

namespace Texts {

    //error texts
    struct Error{
        static constexpr const char* TEXT_TOO_MUCH_RANGES_ERROR = "Too much values for range! Try just 2 next time.";
        static constexpr const char* TEXT_NO_CHARACTER_TYPES_SELECTED_ERROR = "Error: No character types selected! or something went wrong!(probably wrong argument count, try again.)";
        static constexpr const char* TEXT_INVALID_VALUE_ERROR = "Invalid value! Using default range DEFAULT_MIN_LEN-DEFAULT_MAX_LEN.";
        static constexpr const char* TEXT_INVALID_RANGE_ERROR = "Invalid range! min > max.";
        static constexpr const char* TEXT_ERROR = "Error: ";
        static constexpr const char* TEXT_INVALID_USAGE = "Invalid usage! Please check the arguments and try again.";
        static constexpr const char* TEXT_LIBSODIUM_INIT_ERROR = "Libsodium initialization failed. Please ensure libsodium is properly installed.";
        static constexpr const char* TEXT_OUTPUT_PRINT_FAILED = "Failed to print output. Please check the output stream.";
    };

    struct Warning{
        static constexpr const char* TEXT_WARNING = "Warning: ";
        static constexpr const char* TEXT_USING_DEFAULT_RANGE = "Using default range DEFAULT_MIN_LEN-DEFAULT_MAX_LEN.";
        static constexpr const char* TEXT_TOO_MUCH_LENGTH_VALUES = "Warning: More than two values provided for length. Only the first two will be used as range.";
    };

    struct Info{
        static constexpr const char* TEXT_INFO = "Info: ";
    };
    
    //usage texts
    struct Usage{
        static constexpr const char* TEXT_USAGE_WITHOUT_RANDOM = "Usage without random range: ";
        static constexpr const char* TEXT_USAGE_WITHOUT_RANDOM_ARGS = " <length (between 4 and 256)> <lowercase y/n> <uppercase y/n> <numbers y/n> <symbols y/n>";
        static constexpr const char* TEXT_USAGE_WITH_RANDOM = "Usage with random range: ";
        static constexpr const char* TEXT_USAGE_WITH_RANDOM_ARGS = " <length (between 4 and 256)> <x-y><lowercase y/n> <uppercase y/n> <numbers y/n> <symbols y/n>";
        static constexpr const char* TEXT_USAGE_WITH_RANDOM_EXPLICIT = "  ./kripton -r <min-max> <lowercase y/n> <uppercase y/n> <numbers y/n> <symbols y/n>";
        static constexpr const char* TEXT_USAGE_WITH_RANDOM_IMPLICIT = "  ./kripton <min-max> <lowercase y/n> <uppercase y/n> <numbers y/n> <symbols y/n>";
    };

    //example texts
    struct Example{
        static constexpr const char* TEXT_EXAMPLE = "Example: ";
        static constexpr const char* TEXT_EXAMPLE_ARGS = " 20 y y n n";
        static constexpr const char* TEXT_EXAMPLE_RANDOM = "  ./kripton 20-30 y y y y";
        static constexpr const char* TEXT_EXAMPLE_FIXED = "  ./kripton 16 y y n n";
    };

    //entropy level texts
    struct EntropyLevel{
        static constexpr const char* TEXT_VERY_LOW = " (Very Low)";
        static constexpr const char* TEXT_LOW = " (Low)";
        static constexpr const char* TEXT_MEDIUM = " (Medium)";
        static constexpr const char* TEXT_HIGH = " (High)";
        static constexpr const char* TEXT_VERY_HIGH = " (Very High)";
    };

    //text
    struct General{
        static constexpr const char* TEXT_USING_RANDOM_LENGTH = " Using random length instead.";
        static constexpr const char* TEXT_INVALID_LENGTH = "Invalid length!";
        static constexpr const char* TEXT_GENERATED_PASSWORD = "Generated password: ";
        static constexpr const char* TEXT_LENGTH = "Length: ";
        static constexpr const char* TEXT_KRIPTON = "kripton ";
        static constexpr const char* TEXT_HELP = "try to use - or _ for range seperation. just -r parameter means program will use default range, which is 12-24.";
        static constexpr const char* TEXT_VERSION_HEADER = "Kripton Password Generator";
        static constexpr const char* TEXT_VERSION_NUMBER = "v1.1";
        static constexpr const char* TEXT_VERSION_BUILD = __DATE__ " " __TIME__;
        static constexpr const char* TEXT_VERSION_AUTHOR = "Author: Bekir Efe Öztürk (@dethrandir23)";
        static constexpr const char* TEXT_VERSION_DESC = "A secure and flexible command-line password generator.";
        static constexpr const char* TEXT_ENTROPY = "Entropy: ";
        static constexpr const char* TEXT_BUILD_DATE = "Build date: ";
    };
}