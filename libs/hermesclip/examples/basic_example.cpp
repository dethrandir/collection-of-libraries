/*
    basic_example.cpp
    Basic usage example for the HermesClip library.
    Copies the given command-line argument to the clipboard and prints the clipboard content to stdout.

    Usage:
        ./basic_example "Text to copy to clipboard"
*/

#include "../include/HermesClip.hpp"
#include <string>
#include <iostream>

int main(int argc, char* argv[]) {
    if (!HermesClip::InitHermes()) {
        std::cerr << "Can't initialize libhermes!" << std::endl;
        return 1;
    }
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " \"text\"" << std::endl;
        return 1;
    }
    std::string input = argv[1];
    HermesClip::setClipboardText(input);
    std::cout << HermesClip::getClipboardText() << std::endl;
}