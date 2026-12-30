> Menşei: `dethrandir/hermesclip` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

# HermesClip

HermesClip is a lightweight and cross-platform **header-only** C++ clipboard library.  
It allows you to easily **get** and **set** clipboard text on **Linux**, **Windows**, and **macOS** systems, without requiring heavy external dependencies or frameworks.

---

## ✨ Features

- ✅ Header-only and easy to include
- ✅ Cross-platform support: Windows, macOS, Linux (X11 and Wayland)
- ✅ Text clipboard support
- ✅ Pure C++ with minimal dependencies
- ✅ MIT licensed

> Note: Currently only **text data** is supported. Support for other types (e.g., images) may be added in the future.

---

## 🖥️ Supported Platforms

| Platform | Method               | Dependency                     |
|----------|----------------------|--------------------------------|
| Windows  | Win32 API            | None                           |
| macOS    | Cocoa API            | Objective-C++                  |
| Linux    | xclip / wl-clipboard | External tools (`xclip` or `wl-clipboard`) |

---

## 📦 Usage Example

Put the header file in your project, for example libs/hermesclip/hermesclip.hpp

Init hermes to check that everything is okay:
```cpp
if (!HermesClip::InitHermes()) {
    std::cerr << "Can't initialize HermesClip!" << std::endl;
    return 1;
}
```

To get clipboard text, use:
```cpp
HermesClip::getClipboardText()
```

To set clipboard text, use:
```cpp
HermesClip::setClipboardText(string)
```


> ⚠️ On Linux, make sure `xclip` or `wl-clipboard` is installed depending on your session (X11 or Wayland).

---

## 📁 Project Structure

```
hermesclip/
├── include/              # Header-only library
│   └── HermesClip.hpp
├── examples/             # Example programs
│   └── basic_example.cpp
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
