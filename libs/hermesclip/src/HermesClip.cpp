#include "../include/HermesClip.hpp"
#include <string>
#include <iostream>
#include <cstring>
#include <memory>


namespace HermesClip
{


    #ifdef _WIN32
    bool InitHermes() {
        if (OpenClipboard(nullptr)) {
            CloseClipboard();
            return true;
        }
        return false;
    }

    #include <windows.h>
    void setClipboardText(const std::string& text) {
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

        std::string getClipboardText() {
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


    #elif __APPLE__

    #import <Cocoa/Cocoa.h>

    bool InitHermes() {
        @autoreleasepool {
            NSPasteboard* pb = [NSPasteboard generalPasteboard];
            return pb != nil;
        }
    }

    void setClipboardText(const std::string& text) {
        @autoreleasepool {
            NSPasteboard* pb = [NSPasteboard generalPasteboard];
            [pb clearContents];
            NSString* nsStr = [NSString stringWithUTF8String:text.c_str()];
            [pb setString:nsStr forType:NSPasteboardTypeString];
        }
    }

    std::string getClipboardText() {
    @autoreleasepool {
        NSPasteboard* pb = [NSPasteboard generalPasteboard];
        NSString* nsStr = [pb stringForType:NSPasteboardTypeString];
        if (nsStr) {
            return std::string([nsStr UTF8String]);
        }
        return "";
        }
    }


    #elif __linux__

    namespace Details 
    {

    std::string escape_quotes(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '"') output += "\\\"";
        else output += c;
    }
    return output;
    }

    //x11 functions

    // Function to set clipboard text
    void set_clipboard_text_x11(const std::string& text) {
        try {
            std::string command = "echo \"" + escape_quotes(text) + "\" | xclip -selection clipboard";
            system(command.c_str());
        } catch (const std::exception& e) {
            throw std::runtime_error("Failed to set clipboard text (X11): " + std::string(e.what()));
        }
    }

    // Function to get clipboard text
    std::string get_clipboard_text_x11() {

        std::string text;
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("xclip -selection clipboard -o", "r"), pclose);

        char buffer[128];
        if (!pipe) throw std::runtime_error("Failed to open pipe for clipboard text retrieval");

        while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
            text += buffer;
        }

        return text;
    }

    //wayland functions

    void set_clipboard_text_wayland(const std::string& text) {
        std::string command = "echo \"" + escape_quotes(text) + "\" | wl-copy";
        system(command.c_str());
    }


    std::string get_clipboard_text_wayland(){
        std::string text;
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("wl-paste", "r"), pclose);
        char buffer[128];
        if (!pipe) throw std::runtime_error("Failed to open pipe for clipboard text retrieval.");

        while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
            text += buffer;
        }

        return text;
    }
    
    bool checkIsX11(){

        const char* session = getenv("XDG_SESSION_TYPE");
        if (!session) throw std::runtime_error("Failed to detect session type.");
        return std::string(session).find("x11") != std::string::npos;

    }

    }

    bool InitHermes() {
        if (Details::checkIsX11()) {
            // X11
            FILE* pipe = popen("which xclip", "r");
            if (!pipe) return false;
            char buffer[64];
            bool found = fgets(buffer, sizeof(buffer), pipe) != nullptr;
            pclose(pipe);
            return found;
        } else { // Wayland
            FILE* pipe = popen("which wl-copy", "r");
            if (!pipe) return false;
            char buffer[64];
            bool found = fgets(buffer, sizeof(buffer), pipe) != nullptr;
            pclose(pipe);
            return found;
        }
    }


    void setClipboardText(const std::string& text) {
        if (Details::checkIsX11()) Details::set_clipboard_text_x11(text);
        else Details::set_clipboard_text_wayland(text);
    }

    std::string getClipboardText() {
        return Details::checkIsX11() ? Details::get_clipboard_text_x11() : Details::get_clipboard_text_wayland();
    }

    #else
    #endif

}