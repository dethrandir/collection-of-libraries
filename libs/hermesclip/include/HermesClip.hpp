/*

    Hermesclip is a C++ library for creating and managing clipboards in a cross-platform manner.
    It only provides a simple interface for clipboard operations, such as getting and setting text data.
    The library is designed to be lightweight and easy to use, making it suitable for applications that
    require clipboard functionality without the overhead of larger frameworks.
    
    It only supports text data, and does not handle images or other data types. -for now-

    Hermesclip licensed under the MIT License.
    Feel free to use, modify, and distribute this library in your projects.
    For more information, see the LICENSE file in the root directory of this project.


*/

#pragma once

#include <string>
#include <memory>
#include <iostream>
#include <cstring>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#import <Cocoa/Cocoa.h>
#elif defined(__linux__)
#include <cstdlib>
#include <stdexcept>
#endif

namespace HermesClip {

// Public API
bool InitHermes();
void setClipboardText(const std::string& text);
std::string getClipboardText();

namespace detail { // Internal implementations
#if defined(_WIN32)

    inline bool initHermesImpl() {
        return OpenClipboard(nullptr) ? (CloseClipboard(), true) : false;
    }

    inline void setClipboardTextImpl(const std::string& text) {
        if (!OpenClipboard(nullptr)) return;
        EmptyClipboard();

        HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
        if (!hGlob) {
            CloseClipboard();
            return;
        }

        memcpy(GlobalLock(hGlob), text.c_str(), text.size() + 1);
        GlobalUnlock(hGlob);
        SetClipboardData(CF_TEXT, hGlob);
        CloseClipboard();
    }

    inline std::string getClipboardTextImpl() {
        if (!OpenClipboard(nullptr)) return "";

        HANDLE hData = GetClipboardData(CF_TEXT);
        if (!hData) {
            CloseClipboard();
            return "";
        }

        char* pszText = static_cast<char*>(GlobalLock(hData));
        if (!pszText) {
            CloseClipboard();
            return "";
        }

        std::string text(pszText);
        GlobalUnlock(hData);
        CloseClipboard();
        return text;
    }

#elif defined(__APPLE__)

    inline bool initHermesImpl() {
        @autoreleasepool {
            return [NSPasteboard generalPasteboard] != nil;
        }
    }

    inline void setClipboardTextImpl(const std::string& text) {
        @autoreleasepool {
            NSPasteboard* pb = [NSPasteboard generalPasteboard];
            [pb clearContents];
            [pb setString:[NSString stringWithUTF8String:text.c_str()] 
                forType:NSPasteboardTypeString];
        }
    }

    inline std::string getClipboardTextImpl() {
        @autoreleasepool {
            NSString* str = [[NSPasteboard generalPasteboard] stringForType:NSPasteboardTypeString];
            return str ? std::string([str UTF8String]) : "";
        }
    }

#elif defined(__linux__)

    inline std::string escapeQuotes(const std::string& input) {
        std::string output;
        for (char c : input) {
            if (c == '"') output += "\\\"";
            else output += c;
        }
        return output;
    }

    inline bool isX11() {
        const char* session = std::getenv("XDG_SESSION_TYPE");
        return session && std::string(session).find("x11") != std::string::npos;
    }

    // X11 Implementation
    inline void setClipboardTextX11(const std::string& text) {
        std::string cmd = "echo \"" + escapeQuotes(text) + "\" | xclip -selection clipboard";
        if (std::system(cmd.c_str()) != 0) {
            throw std::runtime_error("Failed to set clipboard (X11)");
        }
    }

    inline std::string getClipboardTextX11() {
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("xclip -selection clipboard -o", "r"), pclose);
        if (!pipe) throw std::runtime_error("Failed to open pipe (X11)");

        std::string result;
        char buffer[128];
        while (fgets(buffer, sizeof(buffer), pipe.get())) {
            result += buffer;
        }
        return result;
    }

    // Wayland Implementation
    inline void setClipboardTextWayland(const std::string& text) {
        std::string cmd = "echo \"" + escapeQuotes(text) + "\" | wl-copy";
        if (std::system(cmd.c_str()) != 0) {
            throw std::runtime_error("Failed to set clipboard (Wayland)");
        }
    }

    inline std::string getClipboardTextWayland() {
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("wl-paste", "r"), pclose);
        if (!pipe) throw std::runtime_error("Failed to open pipe (Wayland)");

        std::string result;
        char buffer[128];
        while (fgets(buffer, sizeof(buffer), pipe.get())) {
            result += buffer;
        }
        return result;
    }

    inline bool initHermesImpl() {
        if (isX11()) {
            return std::system("which xclip >/dev/null 2>&1") == 0;
        } else {
            return std::system("which wl-copy >/dev/null 2>&1") == 0;
        }
    }

    inline void setClipboardTextImpl(const std::string& text) {
        isX11() ? setClipboardTextX11(text) : setClipboardTextWayland(text);
    }

    inline std::string getClipboardTextImpl() {
        return isX11() ? getClipboardTextX11() : getClipboardTextWayland();
    }

#else
    #error "Unsupported platform!"
#endif
} // namespace detail

// Public API Implementations (inline to avoid multiple definitions)
inline bool InitHermes() { return detail::initHermesImpl(); }
inline void setClipboardText(const std::string& text) { detail::setClipboardTextImpl(text); }
inline std::string getClipboardText() { return detail::getClipboardTextImpl(); }

} // namespace HermesClip