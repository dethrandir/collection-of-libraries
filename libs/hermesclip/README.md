# HermesClip

HermesClip is a lightweight and cross-platform C++ clipboard library.  
It allows you to easily **get** and **set** clipboard text on **Linux**, **Windows**, and **macOS** systems, without requiring heavy external dependencies or frameworks.

---

## ✨ Features

- ✅ Cross-platform support: Windows, macOS, Linux (X11 and Wayland)
- ✅ Text clipboard support
- ✅ Pure C++ with minimal dependencies
- ✅ Easy to integrate into existing projects
- ✅ MIT licensed

> Note: Currently only **text data** is supported. Support for other types (e.g., images) may be added in the future.

---

## 🖥️ Supported Platforms

| Platform | Method       | Dependency       |
|----------|--------------|------------------|
| Windows  | Win32 API    | None             |
| macOS    | Cocoa API    | Objective-C++    |
| Linux    | xclip / wl-clipboard | External tools (`xclip` or `wl-clipboard`) |

---

## 🛠️ Build Instructions

HermesClip uses [CMake](https://cmake.org/) for building.

### 🔧 Requirements:
- C++17 compiler
- `cmake`
- Platform-specific tools (see above)

### 🔨 Building the Library:

```bash
git clone https://github.com/your_username/hermesclip.git
cd hermesclip
mkdir build && cd build
cmake ..
make
```

The static library `libHermesClip.a` will be created in the `build` directory.

---

## 📦 Usage Example

Example: `basic_example.cpp`

```cpp
#include "../include/HermesClip.hpp"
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

    HermesClip::setClipboardText(argv[1]);
    std::cout << HermesClip::getClipboardText() << std::endl;
}
```

### 🔧 Compile:

```bash
g++ -std=c++17 -I../include ../examples/basic_example.cpp ../src/HermesClip.cpp -o basic_example
./basic_example "Hello Clipboard"
```

> ⚠️ On Linux, make sure `xclip` or `wl-clipboard` is installed depending on your session (X11 or Wayland).

---

## 📁 Project Structure

```
hermesclip/
├── include/              # Public header
│   └── HermesClip.hpp
├── src/                  # Implementation
│   └── HermesClip.cpp
├── examples/             # Example programs
│   └── basic_example.cpp
├── CMakeLists.txt
├── LICENSE
└── README.md
```

---

## 📜 License

This project is licensed under the MIT License.  
See the [LICENSE](./LICENSE) file for details.

---

## 🙏 Acknowledgements

- `xclip` and `wl-clipboard` are required on Linux platforms.
- macOS support uses Objective-C++ with Cocoa APIs.
