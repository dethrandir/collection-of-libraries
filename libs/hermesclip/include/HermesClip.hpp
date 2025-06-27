/*

    Hermesclip is a C++ library for creating and managing clipboards in a cross-platform manner.
    It only provides a simple interface for clipboard operations, such as getting and setting text data.
    The library is designed to be lightweight and easy to use, making it suitable for applications that
    require clipboard functionality without the overhead of larger frameworks.
    
    It only supports text data, and does not handle images or other data types. -for now-

    Hermesclip licenced under the MIT License.
    Feel free to use, modify, and distribute this library in your projects.
    For more information, see the LICENSE file in the root directory of this project.


*/

#pragma once

#include <string>


namespace HermesClip 
{


    //Init HermesCLip, and check dependencies.
    bool InitHermes();


    void setClipboardText(const std::string& text);
        // Platform-specific code to set clipboard text goes here.
        // This is a placeholder function and should be implemented based on the target platform.

    std::string getClipboardText();
        // Platform-specific code to get clipboard text goes here.
        // This is a placeholder function and should be implemented based on the target platform.

}